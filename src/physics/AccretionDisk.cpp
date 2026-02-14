#include "physics/AccretionDisk.h"
#include <cmath>
#include <algorithm>

Vec3 AccretionDisk::sampleSegment(const Vec3& p0, const Vec3& p1, const Vec3& viewDir, float timeSec) const {
  if (!p.enabled) return Vec3{0,0,0};

  // Check if segment crosses plane y = 0
  const float y0 = p0.y;
  const float y1 = p1.y;

  // If both on same side or too close to plane without crossing, skip
  if ((y0 > 0.f && y1 > 0.f) || (y0 < 0.f && y1 < 0.f)) return Vec3{0,0,0};

  const float denom = (y0 - y1);
  if (std::fabs(denom) < 1e-8f) return Vec3{0,0,0};

  // Intersection parameter t in [0,1]
  const float t = y0 / denom; // y(t)=0 when p0.y + (p1.y-p0.y)*t = 0
  if (t < 0.f || t > 1.f) return Vec3{0,0,0};

  const Vec3 hit = p0 + (p1 - p0) * t;

  // Radius in XZ plane
  const float r2 = hit.x*hit.x + hit.z*hit.z;
  const float r  = std::sqrt(r2);

  if (r < p.innerR || r > p.outerR) return Vec3{0,0,0};

  // -------- Base disk emission (nice aesthetic gradient) --------
  // Normalize radius within ring
  float u = (r - p.innerR) / (p.outerR - p.innerR);
  u = std::clamp(u, 0.f, 1.f);

  // Temperature-like gradient:
  // inner = hot/white-blue, outer = orange/red
  const Vec3 innerCol{1.20f, 1.10f, 1.40f};
  const Vec3 outerCol{1.30f, 0.55f, 0.15f};

  Vec3 base = lerp(innerCol, outerCol, u);

  // Brightness falloff: stronger near inner edge
  float falloff = std::pow(1.0f - u, 1.6f);
  float edgeSoft = 1.0f;

  // Slight softening near edges so ring isn't hard-cut
  const float edge = 0.06f;
  if (u < edge) edgeSoft = std::clamp(u / edge, 0.f, 1.f);
  if (u > 1.f - edge) edgeSoft = std::clamp((1.f - u) / edge, 0.f, 1.f);

  Vec3 col = base * (p.intensity * (0.25f + 0.75f * falloff) * edgeSoft);

  // Animated turbulence
  if(p.turbulenceEnabled) {
    float ang = std::atan2(hit.z, hit.x);
    float rr = (r - p.innerR) / std::max(1e-6f, p.outerR - p.innerR); // 0 to 1 across ring

    float n = hashNoise(rr * p.turbFreqR, ang * p.turbFreqA, timeSec * p.turbSpeed);

    float wave = 
      std::sin(rr * p.turbFreqR + timeSec * p.turbSpeed) *
      std::sin(ang * p.turbFreqA + timeSec * (p.turbSpeed * 1.3f) + n * 6.28318f);

    float turb = 1.0f + p.turbStrength * (0.35f * wave + 0.65f * (n - 0.5f));
    turb = std::clamp(turb, 0.4f, 2.2f); // Clamp to keep it visually stable
    
    col *= turb;
  }

  // -------- Doppler shift + relativistic beaming --------
  if (p.dopplerEnabled) {
    // Disk rotates around +Y axis in XZ plane.
    // Tangential direction at hit point:
    Vec3 rvec{hit.x, 0.0f, hit.z};

    // If very near center, skip doppler (unstable)
    float rr2 = rvec.x*rvec.x + rvec.z*rvec.z;
    if (rr2 > 1e-8f) {
      Vec3 tangent = normalize(Vec3{-rvec.z, 0.0f, rvec.x}); // CCW around +Y

      // Direction from emitter to observer is opposite of ray direction
      Vec3 toObs = normalize(viewDir * -1.0f);

      // cos(theta): velocity alignment with line-of-sight to observer
      float cosTheta = dot(tangent, toObs);

      // Relativistic Doppler factor δ = 1 / (γ(1 - β cosθ))
      const float beta = std::clamp(p.beta, 0.0f, 0.95f);
      const float gamma = 1.0f / std::sqrt(std::max(1e-6f, 1.0f - beta*beta));
      float denomD = gamma * (1.0f - beta * cosTheta);
      denomD = std::max(1e-6f, denomD);
      float delta = 1.0f / denomD;

      // Clamp to keep it stable/art-directed
      delta = std::clamp(delta, 0.55f, 2.8f);

      // Beaming: intensity scales roughly with δ^3 (good visual approximation)
      float beam = delta * delta * delta;

      // Color shift: blue boosted on approaching side, red boosted on receding side
      // (simple, effective “cinematic realism”)
      Vec3 shifted = col;
      shifted.x *= (1.0f / delta); // red down when blue-shifted
      shifted.z *= delta;          // blue up when approaching
      shifted *= beam;

      col = shifted;
    }
  }

  return col;
}