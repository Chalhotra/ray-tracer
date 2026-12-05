#ifndef CAMERA_H
#define CAMERA_H
#include "hittable.h"

class camera {
   public:
    double image_aspect_ratio = 1.0;
    int image_width = 100;
    int samples_per_pixel = 10;
    int max_recursion_depth = 10;

    void render(const hittable& world) {
        initialize();
        std::cout << "P3\n" << image_width << " " << image_height << "\n255\n";

        for (int i = 0; i < image_height; i++) {
            std::clog << "Number of scan lines remaining: "
                      << (image_height - i) << std::flush;
            for (int j = 0; j < image_width; j++) {
                auto pixel_center =
                    pixel00_loc + (j * pixel_delta_u) + (i * pixel_delta_v);
                auto ray_direction = pixel_center - camera_center;

                // ray r{camera_center, ray_direction};

                color3 pixel_color{0, 0, 0};

                for (int sample = 0; sample < samples_per_pixel; sample++) {
                    ray r = get_ray(j, i);
                    pixel_color += ray_color(r, max_recursion_depth, world);
                }
                write_color(std::cout, pixel_samples_scale * pixel_color);
            }
        }
    }

   private:
    int image_height;
    point3 pixel00_loc, camera_center;
    vec3 pixel_delta_u, pixel_delta_v;
    double pixel_samples_scale;

    ray get_ray(int i, int j) const {
        auto offset = sample_square();
        auto pixel_sample = pixel00_loc + (pixel_delta_u * (offset.x() + i)) +
                            (pixel_delta_v * (offset.y() + j));

        const auto origin = camera_center;
        const auto direction = (pixel_sample - camera_center);

        return ray{origin, direction};
    }

    vec3 sample_square() const {
        return vec3{random_double() - 0.5, random_double() - 0.5, 0};
    }
    void initialize() {
        image_height = int(image_width / image_aspect_ratio);
        image_height = std::max(1, image_height);

        auto focal_length = 1.0;

        auto viewport_height = 2.0;
        auto viewport_width =
            ((double)image_width / image_height) * viewport_height;

        camera_center = point3(0, 0, 0);

        auto viewport_u = point3{viewport_width, 0, 0};
        auto viewport_v = point3{0, -viewport_height, 0};

        pixel_delta_u = (viewport_u / image_width);
        pixel_delta_v = (viewport_v / image_height);

        auto viewport_upper_left = camera_center - vec3{0, 0, focal_length} -
                                   viewport_u / 2 - viewport_v / 2;

        pixel00_loc =
            viewport_upper_left + 0.5 * (pixel_delta_u + pixel_delta_v);

        pixel_samples_scale = 1.0 / (samples_per_pixel);
    }
    color3 ray_color(const ray& r, int depth, const hittable& world) const {
        if (depth <= 0) {
            return color3{0, 0, 0};
        }
        hit_record rec;
        if (world.hit(r, interval(0.0001, infinity), rec)) {
            auto direction = random_on_hemisphere(rec.normal);
            return 0.5 * ray_color(ray(rec.p, direction), depth - 1, world);
        }

        auto y_coord = unit_vector(r.direction()).y();
        auto a = 0.5 * (y_coord + 1.0);
        return (1.0 - a) * color3{1.0, 1.0, 1.0} + a * color3{0.5, 0.7, 1.0};
    }
};

#endif
