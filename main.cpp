#include <iostream>

#include "color.h"
#include "ray.h"
#include "vec3.h"

bool hit_sphere(const ray& r, const point3& sphere_center, double radius) {
    vec3 oc = sphere_center - r.origin();
    auto a = dot(r.direction(), r.direction());
    auto b = dot((-2 * r.direction()), oc);
    auto c = dot(oc, oc) - radius * radius;
    auto discriminant = b * b - 4 * a * c;
    return (discriminant >= 0);
}
color3 ray_color(const ray& r) {
    point3 sphere_center = point3{0, 0, -1};

    bool hit_sph = hit_sphere(r, sphere_center, 0.5);
    if (hit_sph) {
        return color3{1, 0, 0};
    }
    vec3 unit_direction = unit_vector(r.direction());
    auto a = 0.5 * (unit_direction.y() + 1.0);
    return (1.0 - a) * color3(1.0, 1.0, 1.0) + a * color3(0.5, 0.7, 1.0);
}
int main() {
    // Image dims

    auto aspect_ratio = 16.0 / 9.0;
    int image_width = 400;

    int image_height = image_width / aspect_ratio;
    image_height = (image_height < 1) ? 1 : image_height;

    auto focal_length = 1.0;

    auto viewport_height = 2.0;
    auto viewport_width =
        ((double)image_width / image_height) * viewport_height;

    auto camera_center = point3(0, 0, 0);

    auto viewport_u = point3{viewport_width, 0, 0};
    auto viewport_v = point3{0, -viewport_height, 0};

    auto pixel_delta_u = viewport_u / image_width;
    auto pixel_delta_v = viewport_v / image_height;

    auto viewport_upper_left = camera_center - vec3{0, 0, focal_length} -
                               viewport_u / 2 - viewport_v / 2;

    auto pixel00_loc =
        viewport_upper_left + 0.5 * (pixel_delta_u + pixel_delta_v);

    // Renderer

    std::cout << "P3\n" << image_width << " " << image_height << "\n255\n";

    for (int i = 0; i < image_height; i++) {
        std::clog << "Number of scan lines remaining: " << (image_height - i)
                  << std::flush;
        for (int j = 0; j < image_width; j++) {
            auto pixel_center =
                pixel00_loc + (j * pixel_delta_u) + (i * pixel_delta_v);
            auto ray_direction = pixel_center - camera_center;

            ray r{camera_center, ray_direction};

            color3 pixel_color = ray_color(r);
            std::cerr << "pixel00_loc: " << pixel00_loc << '\n';
            std::cerr << "pixel_delta_u: " << pixel_delta_u << '\n';
            std::cerr << "pixel_delta_v: " << pixel_delta_v << '\n';
            write_color(std::cout, pixel_color);
        }
    }
}