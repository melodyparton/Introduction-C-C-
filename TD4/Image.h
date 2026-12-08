#pragma once

#include "Vec3.h"

// using keyword allow to define name alias
using Color = Vec3;

struct Image
{
    // Use operator() to access elements as operator[] can only be used with a single input up to C++23.
    // If possible prefer using :
    //     https://en.cppreference.com/w/cpp/language/operators#Array_subscript_operator
    // however MSVC compiler does not support it yet :
    //     https://en.cppreference.com/w/cpp/compiler_support/23

    // when using operator() or operator[] to access elements of your class, it is often required to provide both const
    // and non const access (main exception : immutable class). The const access is required to be able to use the
    // operator on object that are marked as const. The non const operator is required to allow :
    //  my_instance(i,j) = Color{...};
    const Color& operator()(const int x, const int y) const
    {
        return pixels_[y*width_ + x];
    }
    Color& operator()(const int x, const int y)
    {
        return pixels_[y*width_ + x];
    }

    static constexpr int width_ = 384*2;
    static constexpr int height_ = 256*2;
    Color pixels_[width_*height_];
};

// saves an image to file
void writeImagePPM(const Image& image, const std::string& filename);
// this function is not a method of image to limit responsibility of the image class (i.e. it represents an image, nothing more)
// if other export function are required (JPEG, PNG, ...), this prevents the interface of Image to grow too much.