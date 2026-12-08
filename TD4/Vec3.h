#pragma once

#include <cmath>
#include <iostream>

/** Represent a vector in R^3
 */
struct Vec3
{
    float components[3] = { 0.0, 0.0, 0.0 };

    // allow to write : Vec3 vec; vec[i];
    float operator[](int i) const { return components[i]; }

    // generate all comparison operations using default (lexicographical) order
    auto operator<=>(const Vec3&) const = default;
};

// Function marked with the keyword inline can keep their implementation in the .h file,
// otherwise the implementation should go in .cpp file (exception : templated function).

// create a vector with all components equal to input
inline Vec3 makeVec3(const float val)
{
    return { val, val, val };
}

// In most operation Vec3 is taken by const reference as its size is bigger than the size of a pointer
// It is still quite small, so passing it by value would be acceptable.

// dot product between two vectors
inline float dot(const Vec3& v0, const Vec3& v1)
{
    return v0.components[0] * v1.components[0]
         + v0.components[1] * v1.components[1]
         + v0.components[2] * v1.components[2];
}

// cross product between two vectors
inline Vec3 cross(const Vec3& v0, const Vec3& v1)
{
    return {v0.components[1] * v1.components[2] - v0.components[2] * v1.components[1],
                v0.components[2] * v1.components[0] - v0.components[0] * v1.components[2],
                v0.components[0] * v1.components[1] - v0.components[1] * v1.components[0] };
}

// square of Euclidean norm
inline float squaredLength(const Vec3& v)
{
    return v.components[0] * v.components[0]
         + v.components[1] * v.components[1]
         + v.components[2] * v.components[2];
}

// Euclidean norm
inline float length(const Vec3& p)
{
    return std::sqrt(squaredLength(p));
}

// Normalize vector if not null
inline Vec3 normalize(const Vec3& v)
{
    float norm = length(v);
    if (norm != 0.0) {
        return { v.components[0] / norm, v.components[1] / norm, v.components[2] / norm };
    }
    return v;
}

// Operators can be defined outside the class/struct.
// This typically advised to keep a symmetry between the two operands in binary operation and compulsory for operator<<.
// For binary operation defined in the class, the operator only require one input, the second being the "this" instance.
// If access to private field are required, the operator can be defined as friend in the class/struct.

inline Vec3 operator+(const Vec3& v0, const Vec3& v1) {
    return {{ v0.components[0] + v1.components[0], v0.components[1] + v1.components[1], v0.components[2] + v1.components[2] }};
}

inline Vec3 operator-(const Vec3& v0, const Vec3& v1) {
    return {{ v0.components[0] - v1.components[0], v0.components[1] - v1.components[1], v0.components[2] - v1.components[2]}};
}

inline Vec3 operator*(const float t, const Vec3& v) {
    return {{t*v.components[0], t*v.components[1], t*v.components[2] }};
}

inline Vec3 operator-(const Vec3 &v) { return {-v.components[0], -v.components[1], -v.components[2] }; }

inline std::ostream& operator<<(std::ostream& out, const Vec3& v)
{
    return out << v.components[0] << " " << v.components[1] << " " << v.components[2];
}

// other operators can be defined such as +=, -=, ...

// note : as commented above, implementation of templated function should be provided in the .h file to be usable
// in files that include the current .h

// Applies a unary operation component-wise to a Vec3 and returns the resulting Vec3
// templated code is used to allow optimization by compiler
template <typename Op>
Vec3 applyComponentWise(const Vec3& input, Op op)
{
    return { op(input[0]), op(input[1]), op(input[2]) };
}

// Applies a binary operation component-wise between two Vec3 objects and returns the resulting Vec3.
template <typename Op>
Vec3 applyComponentWise(const Vec3& vec_1, const Vec3& vec_2, Op op)
{
    return { op(vec_1[0], vec_2[0]),
                        op(vec_1[1], vec_2[1]),
                        op(vec_1[2], vec_2[2]) };
}

inline Vec3 componentWiseMultiplication(const Vec3& v0, const Vec3& v1)
{
    return { v0.components[0] * v1.components[0],
                v0.components[1] * v1.components[1],
                v0.components[2] * v1.components[2]} ;
}
