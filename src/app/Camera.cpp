#include "app/Camera.h"
#include <cmath>
#include <algorithm>

void Camera::orbit(float dx, float dy){
    yaw += dx * 0.005f;
    pitch += dy * 0.005f;

    // Limit pitch to avoid gimbal lock
    const float limit = 1.45f; // ~85 degrees
    pitch = std::clamp(pitch, -limit, limit);
}

void Camera::clampRadius(){
    radius = std::clamp(radius, 2.0f, 80.0f);
}

void Camera::zoomIn(float dt){
    radius *= std::exp(-zoomSpeed * dt);
    clampRadius();
}

void Camera::zoomOut(float dt){
    radius *= std::exp(+zoomSpeed * dt);
    clampRadius();
}

CameraBasis Camera::basis() const {
    // Orbit camera around origin (0,0,0)
    Vec3 pos{
        radius * std::cos(pitch) * std::cos(yaw),
        radius * std::sin(pitch),
        radius * std::cos(pitch) * std::sin(yaw)
    };

    Vec3 target{0,0,0};
    Vec3 forward = normalize(target - pos);
    Vec3 worldup{0,1,0};
    Vec3 right = normalize(cross(forward, worldup));
    Vec3 up = cross(right, forward);

    CameraBasis b;
    b.pos = pos;
    b.forward = forward;
    b.right = right;
    b.up = up;
    b.tanHalfFovY = std::tan(radians(fovY_deg) * 0.5f);
    return b;
}