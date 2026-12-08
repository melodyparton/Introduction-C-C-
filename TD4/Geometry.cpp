#include "Geometry.h"

// --------------------------------------------------------------------

inline Vec3 normalFromPosition(const Sphere &sphere, const Vec3 &position)
{
    Vec3 normal = position - sphere.center;
    normal = (1.0F/length(normal)) * normal;
    return normal;
}

// could return an interval...
float intersect(const Ray& ray, const Sphere& sphere)
{
    //TODO make it more robust.... see
    // https://en.wikipedia.org/wiki/Quadratic_equation
#if 1
    Vec3 oc = sphere.center - ray.origin_;
    auto a = dot(ray.direction_, ray.direction_);
    auto b = -2.0F * dot(ray.direction_, oc);
    auto c = dot(oc, oc) - sphere.radius*sphere.radius;
    auto discriminant = b*b - 4.0F*a*c;

    if (discriminant < 0) {
        return std::numeric_limits<float>::infinity();
    } else {
        float sqrt_delta = std::sqrt(discriminant);
        auto root = (-b - sqrt_delta ) / (2.0F*a);
        if (root < 0.0F) {
            root = (-b + sqrt_delta) / a;
            if (root < 0.0F)
                return std::numeric_limits<float>::infinity();
        }
        return root;
    }
#else
    Vec3 oc = sphere.center - ray.origin;

    auto a = dot(ray.direction, ray.direction);
    auto h = dot(ray.direction, oc);
    auto c = squaredLength(oc) - sphere.radius*sphere.radius;

    auto discriminant = h*h - a*c;
    if (discriminant < 0)
        return std::numeric_limits<float>::infinity();

    auto sqrt_delta = std::sqrt(discriminant);

    auto root = (h - sqrt_delta) / a;
    if (root <= ray_range.min_ || ray_range.max_ <= root) {
        root = (h + sqrt_delta) / a;
        if (root <= ray_range.min_ || ray_range.max_ <= root)
            return std::numeric_limits<float>::infinity();
    }

    return root;
#endif
}

bool hit(const Sphere& sphere, const Ray& ray, HitRecord& hit_record) {
    const float t_sphere = intersect(ray, sphere);
    if (t_sphere!=std::numeric_limits<float>::infinity() && t_sphere<hit_record.t_min_) {
        hit_record.t_min_ = t_sphere;
        hit_record.position_ = ray.origin_ + t_sphere * ray.direction_;
        hit_record.normal_ = normalFromPosition(sphere, hit_record.position_);
        return true;
    }
    return false;
}

// -------------------------------------------------------------
