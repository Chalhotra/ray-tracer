#include "constants.h"
#include "hittable.h"
#include "hittable_list.h"
#include "sphere.h"

color3 ray_color(const ray& r, const hittable& world) {
    hit_record rec;
    if (world.hit(r, interval(0, infinity), rec)) {
        return 0.5 * (rec.normal + color3(1, 1, 1));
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

    // World
    hittable_list world;
    world.add(make_shared<sphere>(point3(0, 0, -1), 0.5));
    world.add(make_shared<sphere>(point3(0, -100.5, -1), 100));
    // Camera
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

            color3 pixel_color = ray_color(r, world);
            std::cerr << "pixel00_loc: " << pixel00_loc << '\n';
            std::cerr << "pixel_delta_u: " << pixel_delta_u << '\n';
            std::cerr << "pixel_delta_v: " << pixel_delta_v << '\n';
            write_color(std::cout, pixel_color);
        }
    }
}
