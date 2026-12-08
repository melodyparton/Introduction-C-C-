#pragma once

#include "Hittable.h"
#include "Vec3.h"

// --------------------------------------------------------------------

struct Sphere
{
    Vec3 center = {};
    float radius = 1.0F;
};

// --------------------------------------------------------------------

bool hit(const Sphere& sphere, const Ray& ray, HitRecord& hit_record);

// --------------------------------------------------------------------
