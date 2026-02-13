#pragma once
#include "math/Vec3.h"

/// Ray: origin + direction (direction should be normalized).
struct Ray {
    Vec3 origin;
    Vec3 dir;
};