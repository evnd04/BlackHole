#pragma once
#include "math/Vec3.h"
#include "ray/RayTracer.h"

/**
 * Orbit camera (yaw/pitch/radius) around origin.
 *
 * Controls:
 *  - orbit(dx,dy): mouse drag updates yaw/pitch
 *  - zoomIn(dt):   decreases radius (closer)
 *  - zoomOut(dt):  increases radius (farther)
 */
class Camera {
public:
  float yaw = 0.6f;      // radians
  float pitch = 0.25f;   // radians
  float radius = 12.0f;  // distance from origin
  float fovY_deg = 55.0f;

  // Zoom speed (units per second in multiplicative form)
  // Higher = faster zoom change
  float zoomSpeed = 1.8f;

  // Mouse drag => orbit
  void orbit(float dx, float dy);

  // Keyboard zoom (dt = seconds since last frame)
  void zoomIn(float dt);
  void zoomOut(float dt);

  // Produce basis vectors for ray generation
  CameraBasis basis() const;

private:
  static float radians(float deg){ return deg * 0.01745329251994329577f; }

  // Keep radius in a sane range
  void clampRadius();
};