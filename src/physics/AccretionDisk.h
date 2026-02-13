#pragma once
#include "math/Vec3.h"

/**
 * Simple accretion disk model:
 * - Disk is a plane y = yPlane
 * - It emits light in a ring between innerR and outerR
 * - Emission is stronger near the innerR
 */
struct DiskParams {
  float yPlane = -0.5f;    // height of the disk plane
  float innerR = 3.0f;     // inner radius of the emitting ring
  float outerR = 6.0f;     // outer radius of the emitting ring
  float intensity = 0.9f;
  bool enabled = true;
};

struct AccretionDisk {
    DiskParams p;

    /**
    * sampleSegment(pos, posNext):
    * If the segment crosses the disk plane, compute intersection point.
    * If intersection radius is inside ring, return additive RGB emission.
    *
    * Returns: Vec3(r,g,b) additive color.
    */

    Vec3 sampleSegment(const Vec3& pos, const Vec3& posNext) const {
        if(!p.enabled) return {0,0,0};

        float y0 = pos.y - p.yPlane;
        float y1 = posNext.y - p.yPlane;

        //Segment endpoints on same side => no crossing
        if((y0 > 0 && y1 > 0) || (y0 < 0 && y1 < 0)) return {0,0,0};

        //Solve for interpolation fraction t where y(t) = 0 (plane)
        float t = y0/(y0-y1 + 1e-12f); //add small epsilon to avoid div-by-zero
        if(t < 0.0f || t > 1.0f) return {0,0,0}; //should not happen due to earlier test

        Vec3 hit = pos + (posNext - pos) * t;

        //radial distance in disk plane
        float rh = std::sqrt(hit.x * hit.x + hit.z * hit.z);
        if(rh < p.innerR || rh > p.outerR) return {0,0,0};

        //radial fall off: brighter near innerR
        float radial = 1.0f - (rh - p.innerR) / (p.outerR - p.innerR);
        float glow = p.intensity * radial * radial; //quadratic falloff

        //warm color
        return {glow * 1.0f, glow * 0.6f, glow * 0.2f};
    }
};