#pragma once
#include "math/Vec3.h"
#include <cmath>

/**
 * Parameters controlling the look + performance of the field.
 * Units are arbitrary (a "visual simulation").
 */
struct BlackHoleParams {
  float Rs = 1.0f;     // event horizon radius (capture threshold)
  float GM = 0.7f;     // bending strength
  float eps = 1e-4f;   // softening to avoid blow-up at r ~ 0
  float Rmax = 80.0f;  // escape radius; beyond this we treat the ray as escaped
};

/**
 * BlackHoleField: provides the gravitational influence used by the ray integrator.
 * Pure logic, no rendering, no SDL.
 */
class BlackHoleField {
public:
  BlackHoleField() = default;
  explicit BlackHoleField(const BlackHoleParams& params) : p_(params) {}

  // Accessors so other code (main.cpp) can configure the black hole safely.
  BlackHoleParams& params() { return p_; }
  const BlackHoleParams& params() const { return p_; }

  /// If ray position is inside Rs, we consider it captured and render black.
  bool captured(const Vec3& pos) const {
    return length(pos) < p_.Rs;
  }

  /// If ray is far away, we stop marching and sample background.
  bool escaped(const Vec3& pos) const {
    return length(pos) > p_.Rmax;
  }

  /**
   * "Bend acceleration" toward the origin.
   * This is an approximation used to change the ray direction as it marches.
   *
   * We use: acc = -GM * pos / |pos|^3   (Newton-like)
   * with softening eps to keep it stable near 0.
   */
  Vec3 bendAccel(const Vec3& pos) const {
    float r2 = length2(pos) + p_.eps;
    float r = std::sqrt(r2);
    float inv_r3 = 1.0f / (r2 * r);
    return pos * (-p_.GM * inv_r3);
  }

private:
  BlackHoleParams p_{};
};