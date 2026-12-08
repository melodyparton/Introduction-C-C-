#include "Vec3.h"

#include <cassert>

bool approxEqual(const Vec3& v0, const Vec3& v1, double epsilon)
{
    return std::abs(v0.components[0]-v1.components[0]) <= epsilon
           && std::abs(v0.components[1]-v1.components[1]) <= epsilon
           && std::abs(v0.components[2]-v1.components[2]) <= epsilon
           ;
}

int main()
{
    Vec3 v_0 {{0.0, 0.0 , 0.0}};
    Vec3 v_x {{1.0, 0.0 , 0.0}};
    Vec3 v_y {{0.0, 1.0 , 0.0}};
    Vec3 v_z {{0.0, 0.0 , 1.0}};
    Vec3 v_xyz {{1.0, 1.0 , 1.0}};

    // dot
    assert(dot(v_x,v_y)==0.0);
    assert(dot(v_x,v_xyz)==1.0);
    assert(dot(v_y,v_xyz)==1.0);
    assert(dot(v_z,v_xyz)==1.0);
    assert(dot(v_xyz,v_xyz)==3.0);

    // cross
    assert(approxEqual(cross(v_x,v_x), v_0, 0.0));
    assert(approxEqual(cross(v_x,v_y), v_z, 0.0));
    assert(approxEqual(cross(v_x,v_z), -v_y, 0.0));

    // squared length
    assert(squaredLength(v_0)==0.0);
    assert(squaredLength(v_x)==1.0);
    assert(squaredLength(v_xyz)==3.0);

    assert(length(v_0)==0.0);
    assert(length(v_x)==1.0);
    assert(length(v_xyz)==std::sqrt(3.0));

    assert(approxEqual(v_x+v_0,v_x,0.0F));
    assert(approxEqual(v_x+v_y+v_z,v_xyz,0.0F));
    assert(approxEqual(v_x-v_x,v_0,0.0F));
    assert(approxEqual(v_xyz-v_x-v_y-v_z,v_0,0.0F));

    //TODO beware of floating point comparisons !!!! add a test showing the problems !
}