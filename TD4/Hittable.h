#pragma once

#include "Ray.h"
#include "Interval.h"

#include <memory>

/**
 * @struct HitRecord
 * @brief Stores the details of a ray-object intersection.
 *
 * This structure is used to store information about a ray's intersection with an object. It is typically populated
 * during a ray tracing calculation when a ray hits an object. The `HitRecord` contains information about the intersection
 * point (`position_`), the surface normal at the intersection (`normal_`), and the distance along the ray at which the
 * intersection occurs (`t_min_`).
 *
 * The absence of intersection is represented by an infinite value for `t_min_`.
 *
 * The `HitRecord` is generally used to communicate intersection details between the `hit` function of an object (such as
 * a sphere or plane) and the broader ray tracing algorithm.
 */
struct HitRecord
{
    float t_min_ = std::numeric_limits<float>::infinity();
    Vec3 position_;
    Vec3 normal_;
};
