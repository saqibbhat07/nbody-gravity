#include "nbody/svg.hpp"

#include <algorithm>
#include <cstddef>
#include <fstream>
#include <stdexcept>

namespace nbody {

void write_svg(const std::string& filename, const std::vector<std::vector<Vec2>>& paths) {
    constexpr double width = 800.0;
    constexpr double margin = 40.0;
    const std::vector<std::string> colours{"#ffd166", "#4cc9f0", "#ef476f", "#06d6a0"};

    Vec2 low{1e300, 1e300};
    Vec2 high{-1e300, -1e300};
    for (const auto& path : paths) {
        for (const Vec2 point : path) {
            low = {std::min(low.x, point.x), std::min(low.y, point.y)};
            high = {std::max(high.x, point.x), std::max(high.y, point.y)};
        }
    }
    if (!(high.x > low.x)) {
        throw std::runtime_error("nothing to draw");
    }
    const double scale = (width - 2 * margin) / (high.x - low.x);
    const double height = scale * (high.y - low.y) + 2 * margin;

    // SVG's y axis points down, so flip it.
    const auto to_page = [&](Vec2 p) {
        return Vec2{margin + scale * (p.x - low.x), margin + scale * (high.y - p.y)};
    };

    std::ofstream out(filename);
    out << "<svg xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 " << width << ' '
        << height << "\">\n<rect width=\"100%\" height=\"100%\" fill=\"#0b1021\"/>\n";
    for (std::size_t i = 0; i < paths.size(); ++i) {
        if (paths[i].empty()) {
            continue;
        }
        const std::string& colour = colours[i % colours.size()];
        out << "<polyline fill=\"none\" stroke-width=\"2\" stroke=\"" << colour
            << "\" points=\"";
        for (const Vec2 point : paths[i]) {
            const Vec2 page = to_page(point);
            out << page.x << ',' << page.y << ' ';
        }
        const Vec2 end = to_page(paths[i].back());
        out << "\"/>\n<circle r=\"9\" cx=\"" << end.x << "\" cy=\"" << end.y
            << "\" fill=\"" << colour << "\"/>\n";
    }
    out << "</svg>\n";
    out.close();
    if (!out) {
        throw std::runtime_error("could not write " + filename);
    }
}

}  // namespace nbody
