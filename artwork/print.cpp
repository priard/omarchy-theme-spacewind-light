// Assemble high-resolution landscape plates and export each frame from RGB.
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>
#include <webp/encode.h>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <numeric>
#include <sstream>
#include <stdexcept>
#include <string>

using namespace cv;
using std::string;
namespace fs = std::filesystem;

Mat read(const string &path) {
    Mat image = imread(path, IMREAD_COLOR);
    if (image.empty()) throw std::runtime_error("Cannot load " + path);
    return image;
}

Mat enlargement(const string &name, const string &collection, const string &suffix) {
    Mat paper = read("artwork/" + collection + "/" + name + ".png");
    Mat image = read("build/scale/cels/" + name + suffix + ".png");
    CV_Assert(image.size() == paper.size() * 4);
    // Keep fine original brush marks alongside the reconstructed edges.
    resize(paper, paper, image.size(), 0, 0, INTER_CUBIC);
    addWeighted(image, .88, paper, .12, 0., image);
    return image;
}

// Each full-resolution drawing has its own windmill perspective. The
// transparent inserts include the hub and the top of the lattice tower.
void windmill(Mat &painting, Point origin, const string &view) {
    Mat detail = imread("artwork/details/windmill-" + view + ".png", IMREAD_UNCHANGED);
    CV_Assert(!detail.empty() && detail.type() == CV_8UC4);
    Mat area = painting(Rect(origin, detail.size()));
    for (int y = 0; y < area.rows; ++y) {
        for (int x = 0; x < area.cols; ++x) {
            const auto ink = detail.at<Vec4b>(y,x);
            auto &base = area.at<Vec3b>(y,x);
            for (int c = 0; c < 3; ++c)
                base[c] = saturate_cast<uchar>(std::lerp(double(base[c]), double(ink[c]), ink[3] / 255.));
        }
    }
}

// The mail boat floats in open sky. The join runs through sky in both
// drawings so the coastline and the clouds stay on the original plate.
void mailBoat(Mat &panorama) {
    const Rect source(1100, 255, 410, 260);
    Mat area = panorama(Rect(source.tl() * 4, source.size() * 4));
    Mat boat = read("artwork/details/airmail.png");
    resize(boat, boat, area.size(), 0, 0, INTER_LANCZOS4);
    // Coordinates in the original landscape crop, before enlargement.
    const std::vector<Point> outline{
        {20,129}, {130,46}, {158,15}, {340,12}, {389,48}, {292,152},
        {299,206}, {266,209}, {263,245}, {85,245}, {20,220}
    };
    Mat mask(source.size(), CV_8U, Scalar(0));
    fillPoly(mask, std::vector{outline}, Scalar(255));
    GaussianBlur(mask, mask, Size(25,25), 3.5);
    resize(mask, mask, area.size(), 0, 0, INTER_LINEAR);
    for (int y = 0; y < area.rows; ++y) {
        for (int x = 0; x < area.cols; ++x) {
            Vec3b &base = area.at<Vec3b>(y,x);
            Vec3b cel = boat.at<Vec3b>(y,x);
            // Retain the landscape gradient through the open rigging.
            auto sky = [](Vec3b color) {
                return color[0] > 193 && color[0] - color[2] > 110 &&
                       color[1] > 90 && color[1] - color[2] > 28;
            };
            if (sky(base) && sky(cel)) continue;
            const double a = mask.at<uchar>(y,x) / 255.;
            for (int c=0; c<3; ++c)
                base[c] = saturate_cast<uchar>(std::lerp(double(base[c]), double(cel[c]), a));
        }
    }
}

// Use the largest exact integer crop. All desktop sizes come from the same
// print, including the 43:18 and 12:5 panels commonly sold as ultrawide.
Mat frame(const Mat &print, Size target, double topFraction) {
    int divisor = std::gcd(target.width, target.height);
    int w = target.width/divisor, h = target.height/divisor;
    int units = std::min(print.cols/w, print.rows/h);
    CV_Assert(units >= divisor);
    w *= units;
    h *= units;
    const int top = cvRound((print.rows - h) * topFraction);
    Mat crop = print(Rect((print.cols - w) / 2, top, w, h));
    Mat image;
    // Prefilter large reductions before the final high-quality sampling.
    if (w >= 2*target.width) resize(crop, crop, target*2, 0, 0, INTER_AREA);
    resize(crop, image, target, 0, 0, INTER_LANCZOS4);
    return image;
}

void encode(const Mat &image, const fs::path &path) {
    fs::create_directories(path.parent_path());
    WebPConfig config;
    WebPPicture pic;
    WebPMemoryWriter writer;
    CV_Assert(WebPConfigInit(&config) && WebPPictureInit(&pic));
    config.quality = 96;
    config.use_sharp_yuv = 1;
    config.thread_level = 1;
    config.method = 4;
    pic.width = image.cols;
    pic.height = image.rows;
    pic.use_argb = 1;
    WebPMemoryWriterInit(&writer);
    pic.writer = WebPMemoryWrite;
    pic.custom_ptr = &writer;
    CV_Assert(WebPPictureImportBGR(&pic, image.data, image.step));
    CV_Assert(WebPEncode(&config, &pic));
    WebPPictureFree(&pic);
    std::ofstream out(path, std::ios::binary);
    out.write(reinterpret_cast<const char*>(writer.mem), writer.size);
    out.close();
    WebPMemoryWriterClear(&writer);
    if (!out) throw std::runtime_error("Cannot save " + path.string());
}

int main(int argc, char **argv) {
    if (argc != 3) return 2;
    setNumThreads(4);
    const string name = argv[1], mode = argv[2];
    const int scene = name.at(0) - '0';
    if (scene < 1 || scene > 3) return 2;
    Mat wide = enlargement(name, "masters", "");
    CV_Assert(wide.size() == Size(8688,2896));
    Mat standard = enlargement(name, "academy", "-academy");
    Mat tall = enlargement(name, "portraits", "-portrait");
    if (scene == 1) {
        mailBoat(wide);
        windmill(wide, {180,1120}, "wide");
        windmill(standard, {160,1732}, "standard");
        windmill(tall, {22,4252}, "tall");
    }
    std::ifstream frames("artwork/frames.tsv");
    if (!frames) return 1;
    string line, group, dimensions;
    while (std::getline(frames, line)) {
        std::istringstream sizes(line);
        sizes >> group;
        bool first = true;
        while (sizes >> dimensions) {
            if (first || mode == "--all") {
                int width, height;
                CV_Assert(std::sscanf(dimensions.c_str(), "%dx%d", &width, &height) == 2);
                // Keep the original continuous-tone export for this exact
                // panel. The separate Bayer pass never resizes its input.
                fs::path folder = fs::path("build/continuous") / dimensions;
                // For the sea cliffs keep more of the meadow. For the hangar
                // keep the floor below the wheels when the frame gets wider.
                const bool panorama = width > height*2;
                const Mat &print = panorama ? wide : width < height ? tall : standard;
                double anchor = .5;
                if (panorama && scene == 1) anchor = .93;
                if (!panorama && width > height && scene == 3) anchor = .78;
                auto image = frame(print, {width, height}, anchor);
                encode(image, folder / (name + ".webp"));
                std::cout << name << ' ' << dimensions << std::endl;
            }
            first = false;
        }
    }
}
