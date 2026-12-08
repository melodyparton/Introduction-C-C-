#pragma once

#include <algorithm>
#include <limits>

// Range of floating point values
// All empty interval should be represented by [+\infty,-\infty]
struct Interval
{
    float min_ = std::numeric_limits<float>::infinity();
    float max_ = -std::numeric_limits<float>::infinity();
    // initialization is chosen in such a way that :
    //  - it is easy to test if an interval is empty (min_>max_)
    //  - merge/intersect between two intervals can be implemented in a simple coherent way
};

