#pragma once
#include <cmath>
#include <cstdint>

/**
 * Minimal vector math to keep the project dependency-free.
 * (You could swap this later for glm if you want.)
 */
struct Vec3 {
  float x=0, y=0, z=0;

  Vec3() = default;
  Vec3(float X, float Y, float Z) : x(X), y(Y), z(Z) {}

  // Basic arithmetic
  Vec3 operator+(const Vec3& o) const { return {x+o.x, y+o.y, z+o.z}; }
  Vec3 operator-(const Vec3& o) const { return {x-o.x, y-o.y, z-o.z}; }
  Vec3 operator*(float s) const { return {x*s, y*s, z*s}; }
  Vec3 operator/(float s) const { return {x/s, y/s, z/s}; }

  Vec3& operator+=(const Vec3& o){ x+=o.x; y+=o.y; z+=o.z; return *this; }
  Vec3& operator*=(float s){ x*=s; y*=s; z*=s; return *this; }
};

inline float dot(const Vec3& a, const Vec3& b){ return a.x*b.x + a.y*b.y + a.z*b.z; }

inline Vec3 cross(const Vec3& a, const Vec3& b){
  return {a.y*b.z - a.z*b.y,
          a.z*b.x - a.x*b.z,
          a.x*b.y - a.y*b.x};
}

inline float length2(const Vec3& v){ return dot(v,v); }
inline float length(const Vec3& v){ return std::sqrt(length2(v)); }

/**
 * Normalize a vector.
 * If the vector is near zero, returns (0,0,0) to avoid NaNs.
 */
inline Vec3 normalize(const Vec3& v){
  float l2 = length2(v);
  if (l2 <= 1e-20f) return {0,0,0};
  float inv = 1.0f / std::sqrt(l2);
  return {v.x*inv, v.y*inv, v.z*inv};
}

inline float clamp01(float t){ return (t<0)?0: (t>1)?1:t; }

/**
 * Pack linear RGB floats in [0..1] into ARGB8888:
 *   0xFFRRGGBB
 * SDL texture format used: SDL_PIXELFORMAT_ARGB8888
 */
inline uint32_t packRGB(float r, float g, float b){
  r = clamp01(r); g = clamp01(g); b = clamp01(b);
  uint8_t R = (uint8_t)(r * 255.0f);
  uint8_t G = (uint8_t)(g * 255.0f);
  uint8_t B = (uint8_t)(b * 255.0f);
  return (255u<<24) | (R<<16) | (G<<8) | (B);
}