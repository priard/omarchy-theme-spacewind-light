// A drifting crown of silky filaments, a curved stalk and a rust-colored seed.
// Render against a fixed landscape so that stationary details stay sharp.
#include <QImage>
#include <QPainter>
#include <QPainterPath>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <numbers>
#include <random>
#include <vector>

constexpr double tau = 2 * std::numbers::pi;
struct Seed {
    double start, altitude, depth, curl, phase;
};

static void drawSeed(QPainter &p, double size, double phase, double tilt) {
    // Project the tips around a tilted circular seed head. The down on
    // the near side crosses the far side as the stalk spins.
    p.rotate(tilt);
    p.scale(size, size);
    const double pitch = .4 * sin(phase * 2);
    p.setPen(QPen(QColor(119, 68, 32, 180), .034));
    QPainterPath stalk;
    stalk.quadTo(.095, .48, 0, 1.08);
    p.drawPath(stalk);
    p.setBrush(QColor(212, 85, 24));
    p.drawEllipse(QPointF(0, 1.08), .066, .18);
    p.setPen(QPen(QColor(255, 228, 140), .03));
    p.drawLine(QPointF(.022, .94), QPointF(.024, 1.1));
    p.setBrush(Qt::NoBrush);
    for (int j = 0; j < 34; ++j) {
        double a = phase + tau*j/34;
        double reach = .82 + .11*cos(5.0*a-phase*5);
        double x = cos(a)*reach;
        double y = -.53 + sin(a)*pitch - .09*sin(j*9.0);
        QPainterPath fiber;
        fiber.quadTo(x*.65, y*.24, x, y);
        p.setPen(QPen(QColor(255, 224 + j%4*7, 163 + j%5*20, 165), .027));
        p.drawPath(fiber);
        p.setPen(QPen(QColor(255, 255, 236, 220), .052, Qt::SolidLine, Qt::RoundCap));
        p.drawPoint(QPointF(x,y));
    }
}

int main(int argc, char **argv) {
    if (argc != 4) return 2;
    const bool loop = QString(argv[1]) == "loop";
    const int frames = loop ? 540 : 270;
    const int width = QString(argv[3]).toInt(), height = width*9/32;
    if (width != 3840 && width != 5120 && width != 7680) return 2;
    const QImage base = QImage(argv[2]).scaled(width, height, Qt::IgnoreAspectRatio,
        Qt::SmoothTransformation).convertToFormat(QImage::Format_RGB32);
    if (base.isNull()) return 1;
    std::mt19937 rng(4571);
    auto unit = [&] { return double(rng()) / rng.max(); };
    std::vector<Seed> seeds;
    for (int i = 0; i < (loop ? 38 : 57); ++i)
        seeds.push_back({unit(),unit(),unit(),unit(),tau*unit()});
    std::ranges::sort(seeds, {}, &Seed::depth);
    for (int f = 0; f < frames; ++f) {
        QImage frame = base.copy();
        QPainter p(&frame);
        p.setRenderHint(QPainter::Antialiasing);
        const double t = double(f) / frames;
        for (auto s : seeds) {
            double near = pow(s.depth, 2.8);
            double a = tau*t;
            double drift = loop ? t+s.start : t*(.45+.40*near)+s.start-.22;
            double x = loop ? std::fmod(drift, 1.)*1.12-.06 : 1.-drift;
            double y = .09 + .82*s.altitude;
            // Each harmonic completes whole turns in the loop. The seam
            // of each individual flight path falls outside the frame.
            double eddy = (loop ? 3 : 1)*a+s.phase;
            x += .007*sin(eddy)+.009*cos(2*a+s.phase);
            y += .064*sin(eddy)+.016*sin(3*eddy);
            if (!loop) y -= t*(.32+.54*s.curl) - .18;
            // A local updraft carries the seeds just above the courier.
            // Fall off to zero before the horizontal wrap in the lagoon.
            const double dx = (x - (loop ? .516 : .39)) / .085;
            const double dy = (y - (loop ? .55 : .47)) / .3;
            y -= .24 * std::exp(-dx*dx - dy*dy);
            double z = .86+.14*cos(eddy);
            double scale = height*(.006 + near*(loop ? .029 : .045))*z;
            if (x < -.054 || x > 1.054 || y < -.10 || y > 1.10) continue;
            double visibility = loop ? 1 : std::clamp((.935-t)*4.0,0.,1.);
            p.save();
            p.setOpacity((.68+.30*near)*visibility*visibility*(3-2*visibility));
            p.translate(width*x, height*y);
            drawSeed(p,scale,s.phase+a,(loop ? 37 : -37)+24*sin(eddy)+12*cos(3*eddy+s.phase));
            p.restore();
        }
        p.end();
        if (fwrite(frame.constBits(),frame.sizeInBytes(),1,stdout) != 1) return 1;
    }
}
