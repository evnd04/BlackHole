#pragma once 
#include "math/Vec3.h"
#include <cmath>

/**
 * hash31: quick pseudo-random based on direction vector.
 * Not cryptographic. Only used for star distribution.
 */
inline float hash31(const Vec3& p){
    float h = std::sin(p.x*127.1f + p.y*311.7f + p.z*74.7f) * 43758.5453f;
    return h - std::floor(h);
}

/**
 * sampleSky(dir):
 * Returns a sparse starfield: mostly black, occasional bright star pixels.
 */
inline Vec3 sampleSky(const Vec3& dir, float timeSec){
    Vec3 d = normalize(dir);

    float h = hash31(d*123.45f);

    // sparse threshold => stars are rare
    float stars = (h > 0.995) ? 1.0f : 0.0f;

    // small twinkle animation
    float tw = 0.6f + 0.4f * std::sin(timeSec * 2.0f + h * 50.0f);

    float v = stars * tw;
    return {v, v, v};
}