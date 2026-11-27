#ifndef COLOR3_H
#define COLOR3_H

#include "vec3.h"

#include <iostream>

using color3 = vec3;


void write_color(std::ostream &out, const color3 &color) {
    auto r =color.x();
    auto g =color.y();
    auto b =color.z();


    int rbyte = int(255.999 * r);
    int gbyte = int(255.999 * g);
    int bbyte = int(255.999 * b);

    std::clog << r << " " << g << " " << b << "\n";
    out << rbyte << ' ' << gbyte << ' ' << bbyte << '\n';

}


#endif