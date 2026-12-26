// Assemble high-resolution landscape plates and export each frame from RGB.
#include <opencv2/imgcodecs.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/video/tracking.hpp>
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

Mat enlargement(const string &name, bool portrait) {
    Mat paper = read("artwork/" + string(portrait ? "portraits/" : "masters/") + name + ".png");
    Mat image = read("build/scale/" + name + (portrait ? "-portrait" : "") + ".png");
    CV_Assert(image.size() == paper.size() * 4);
    // Keep fine original brush marks alongside the reconstructed edges.
    resize(paper, paper, image.size(), 0, 0, INTER_CUBIC);
    addWeighted(image, .79, paper, .21, 0., image);
    return image;
}

Mat wash(const Mat &image) {
    Mat field;
    resize(image, field, image.size() / 80, 0, 0, INTER_AREA);
    GaussianBlur(field, field, Size(5, 5), 1.15);
    resize(field, field, image.size(), 0, 0, INTER_CUBIC);
    return field;
}

double smooth(double t) {
    t = std::clamp(t, 0., 1.);
    return t * t * (3 - 2 * t);
}

void insert(Mat &canvas, const string &plate, Rect source, int margin) {
    // Registration coordinates are in the 2172 x 724 landscape, before scaling.
    Mat patch = canvas(Rect(source.tl() * 4, source.size() * 4));
    Mat detail = read("artwork/details/" + plate + ".png");
    resize(detail, detail, patch.size(), 0, 0, INTER_LANCZOS4);

    // Estimate displacement near the joins, keeping the interior of the new
    // illustration untouched. Work at low resolution to ignore brush texture.
    auto guide = [&](const Mat &image) {
        Mat gray;
        resize(image, gray, source.size(), 0, 0, INTER_AREA);
        cvtColor(gray, gray, COLOR_BGR2GRAY);
        return gray;
    };
    Mat flow;
    calcOpticalFlowFarneback(guide(patch), guide(detail), flow, .5, 3, 21, 4, 5, 1.2, 0);
    GaussianBlur(flow, flow, Size(19,19), 4.0);
    resize(flow, flow, patch.size(), 0, 0, INTER_LINEAR);
    Mat weight(patch.size(), CV_32F);
    for (int y=0; y<patch.rows; ++y) {
        for (int x=0; x<patch.cols; ++x) {
            double d = std::min({x, y, patch.cols-1-x, patch.rows-1-y}) / double(margin);
            weight.at<float>(y,x) = smooth(d);
            auto &offset = flow.at<Vec2f>(y,x);
            offset = Vec2f(x,y) + offset * (4 * (1 - smooth(d-0.8)));
        }
    }
    Mat aligned;
    remap(detail, aligned, flow, Mat(), INTER_CUBIC, BORDER_REFLECT_101);
    Mat before = wash(patch), after = wash(aligned);
    for (int y=0; y<patch.rows; ++y) {
        for (int x=0; x<patch.cols; ++x) {
            const float a = weight.at<float>(y,x);
            auto &color = patch.at<Vec3b>(y,x);
            for (int c=0; c<3; ++c) {
                int shift = before.at<Vec3b>(y,x)[c] - after.at<Vec3b>(y,x)[c];
                double matched = aligned.at<Vec3b>(y,x)[c] + std::clamp(shift,-12,12) * (1.0 - .45*a);
                color[c] = saturate_cast<uchar>(std::lerp(double(color[c]), matched, a));
            }
        }
    }
}

// Use the largest exact integer crop. All desktop sizes come from the same
// print, including the 43:18 and 12:5 panels commonly sold as ultrawide.
Mat frame(const Mat &print, Size target, int scene) {
    int divisor = std::gcd(target.width, target.height);
    int w = target.width/divisor, h = target.height/divisor;
    int units = std::min(print.cols/w, print.rows/h);
    CV_Assert(units >= divisor);
    w *= units;
    h *= units;
    int center = print.cols / 2;
    if (target.width < target.height) {
        if (scene == 1) center = 1808;
    } else {
        const double ratio = double(target.width)/target.height;
        if (scene == 1 && ratio < 2.8) {
            // Keep the mill and ribbons in 16:9 / 16:10. Narrower frames
            // favor the complete mail boat and leave the cliff outside.
            center = ratio >= 1.6 ? 3740 : 4440;
        }
        if (scene == 3 && ratio < 1.6) center = 4380;
    }
    const int left = std::clamp(center - w/2, 0, print.cols - w);
    Mat crop = print(Rect(left, (print.rows - h)/2, w, h));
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
    Mat wide = enlargement(name, false);
    CV_Assert(wide.size() == Size(8688,2896));
    if (scene == 1) {
        insert(wide, "airmail", {865,136,640,296}, 115);
        insert(wide, "mill", {322,135,388,280}, 140);
    } else if (scene == 2) {
        insert(wide, "glassreed", {740,135,672,384}, 157);
    } else if (scene == 3) {
        insert(wide, "kestrel", {747,158,920,352}, 155);
    } else return 2;
    Mat tall = enlargement(name, true);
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
                fs::path folder = group == "32x9" ? "backgrounds" : "editions/" + group;
                if (!first) folder = "build/sizes/" + dimensions;
                auto image = frame(group == "9x16" ? tall : wide, {width, height}, scene);
                encode(image, folder / (name + ".webp"));
                std::cout << name << ' ' << dimensions << std::endl;
            }
            first = false;
        }
    }
}
