#pragma once
#include "math/Vec3.h"

/**
 * Accretion disk parameters (stylized).
 * Disk lies on the plane y = 0 and rotates around +Y axis.
 */
struct AccretionDiskParams {
  bool enabled = true;

  float innerR = 2.2f;
  float outerR = 11.0f;
  float intensity = 1.6f;

  // Doppler / beaming controls (more realistic look)
  bool dopplerEnabled = true;
  float beta = 0.5f; // fraction of speed of light; try 0.35–0.60
};

/**
 * AccretionDisk: purely shading/emission logic for a thin disk.
 */
class AccretionDisk {
public:
  AccretionDiskParams p;

  /**
   * Sample emission for a ray segment [p0 -> p1].
   * If the segment crosses the disk plane (y=0) inside the ring,
   * returns an emissive color contribution.
   *
   * viewDir is the current ray direction (from camera into the scene).
   * We use it for Doppler shift (observer direction is -viewDir).
   */
  Vec3 sampleSegment(const Vec3& p0, const Vec3& p1, const Vec3& viewDir) const;

private:
  static float saturate(float x) { return x < 0.f ? 0.f : (x > 1.f ? 1.f : x); }
  static float lerp(float a, float b, float t) { return a + (b - a) * t; }

  static Vec3 lerp(const Vec3& a, const Vec3& b, float t) {
    return Vec3{ lerp(a.x,b.x,t), lerp(a.y,b.y,t), lerp(a.z,b.z,t) };
  }
};