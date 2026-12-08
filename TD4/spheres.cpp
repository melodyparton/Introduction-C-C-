/* Exercice - Visualizing a sphere
We want to visualize a set of user defined spheres. For each pixel of the image, we define a ray r as:
     r(t) = o + t u
with u = (0,0,1), o = (x,y,0) with x and y in [-1,1] and t in range[0,+∞[. The coordinates x and y should be computed from the pixel coordinates. In order to visualize the sphere, we should compute the intersection between the ray and the sphere, i.e. compute the first ray parameter t such that r(t) is a point on the sphere. The derivation of the equation to find t can be found here, it falls down to solving a second degree equation.

First implement 
a Sphere structure
a Ray structure
Then use them for the implementation of an intersect function the  coordinate t of the intersection, -∞ otherwise. 

Once done, you can use the normal of the intersected surface (unit vector) as the color to be displayed. You can then adapt your code to visualize more than one sphere.
*/
#include "Vec3.h"
#include "Image.h"

struct sphere {
    float cx;
    float cy;
    float cz;

    Vec3 center = {{ cx, cy, cz  }};
    float rayon;
};

struct ray {
    float x;
    float y;
    Vec3 u_direction = {{ 0.0, 0.0, 1.0  }};
    Vec3 o_origine = {{ x, y, 0.0  }};
};

//Then use them for the implementation of 
//an intersect function the  coordinate t of the intersection, -∞ otherwise. 

float intersect (sphere s, ray r){
    
    float a = dot(r.u_direction , r.u_direction) ;
    float b = - 2 * dot(r.u_direction , (s.center-r.o_origine));
    float c = dot((s.center-r.o_origine), (s.center-r.o_origine)) - s.rayon*s.rayon;
    float t1 = (-b-b*b - 4*a*c)/sqrt(2*a);
    float t2 = (-b+b*b - 4*a*c)/sqrt(2*a);
    if (t1>0){
        return t1;
    }
    else if (t2>0){
        return t2;
    }

    return (-INFINITY);
}

Vec3 generateNormal(const ray& ray, const sphere hittables)
{
    
    return 0.5F* Color{{ rec.normal_[0]+1.0F, rec.normal_[1]+1.0F, rec.normal_[2]+1.0F }};
    
    
}
