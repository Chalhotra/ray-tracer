#ifndef COLOR3_H
#define COLOR3_H

#include "vec3.h"

using color3 = vec3;

void write_color(std::ostream& out, const color3& color) {
    auto r = color.x();
    auto g = color.y();
    auto b = color.z();

    static const interval intensity{0.000, 0.999};
    int rbyte = int(256 * intensity.clamp(r));
    int gbyte = int(256 * intensity.clamp(g));
    int bbyte = int(256 * intensity.clamp(b));

    std::clog << r << " " << g << " " << b << "\n";
    out << rbyte << ' ' << gbyte << ' ' << bbyte << '\n';
}

#endif