#include "Image.h"
#include "Ray.h"
#include "Hittable.h"
#include "Camera.h"
#include "Geometry.h"
#include "Interval.h"

#include <memory>
#include <random>
#include <vector>
#include <numbers>
#include <array>


Vec3 generateNormal(const Ray& ray, const Sphere hittables[], int hittable_count)
{
    HitRecord rec{};
    for (int i = 0; i < hittable_count; i++) {
        if (hit(hittables[i], ray, rec)) {
            return 0.5F* Color{{ rec.normal_[0]+1.0F, rec.normal_[1]+1.0F, rec.normal_[2]+1.0F }};
        }
    }
    return  Color{{1.0F,1.0F,1.0F}};
}

int main()
{
    // Description of the scene to ray trace

    constexpr float z_offset = 0.75F;

    constexpr int c_num_itables = 5;
    Sphere hittable_primitives[c_num_itables];

    hittable_primitives[0] = Sphere{ .center = {{ 0, 0, z_offset-0.3F }}, .radius = 0.3 };

    hittable_primitives[1] = Sphere{ .center = {{ 1.5, -2.5, z_offset-1.0F }}, .radius = 1.05 };

    hittable_primitives[2] = Sphere{ .center = {{ 1, -1, z_offset-1.5F }}, .radius = 0.3 };

    hittable_primitives[3] = Sphere{ .center = {{ 0, 1, z_offset-0.5F }}, .radius = 0.3 };

    hittable_primitives[4] = Sphere{ .center = {{ 0.25, 0, z_offset-1.2F }}, .radius = 0.75 };


    Image image{};

    const Camera camera { Vec3{ 0.0F, 0.0F, -4.0F },
                          static_cast<float>(Image::width_) / static_cast<float>(Image::height_)};

    for (int j = 0; j < Image::height_; j++) {
        for (int i = 0; i < Image::width_; i++) {
            const float x = 2.0F*static_cast<float>(i) / static_cast<float>(Image::width_-1) - 1.0F;
            const float y = 2.0F*static_cast<float>(j) / static_cast<float>(Image::height_-1) - 1.0F;

            const Ray ray = getCameraRay(camera, x, y);
            const Color color = generateNormal(ray, hittable_primitives, c_num_itables);
            image(i,j) = color;
        }
    }

    writeImagePPM(image, "Img.ppm");
}
