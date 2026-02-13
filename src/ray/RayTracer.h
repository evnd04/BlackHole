#pragma once
#include <cstdint>
#include <vector>
#include <thread>
#include <atomic>
#include <mutex>
#include <condition_variable>

#include "math/Vec3.h"
#include "ray/Ray.h"
#include "physics/Scene.h"

// Quality/perf controls
struct TraceSettings {
  int steps = 140;      // lowered default for speed
  float ds = 0.18f;     // increased default for speed
  bool vignette = true;
};

// Camera basis for ray generation
struct CameraBasis {
  Vec3 pos;
  Vec3 right, up, forward;
  float tanHalfFovY = 0.8f;
};

class RayTracer {
public:
  RayTracer();
  ~RayTracer();

  // Non-copyable (owns threads)
  RayTracer(const RayTracer&) = delete;
  RayTracer& operator=(const RayTracer&) = delete;

  void render(
    std::vector<uint32_t>& outARGB,
    int w, int h,
    const Scene& scene,
    const CameraBasis& cam,
    const TraceSettings& settings,
    float timeSec
  );

private:
  void workerLoop();

  // Thread pool
  std::vector<std::thread> pool_;
  int threads_ = 0;

  // Job data (valid only while a render job is running)
  std::vector<uint32_t>* out_ = nullptr;
  int w_ = 0, h_ = 0;
  const Scene* scene_ = nullptr;
  const CameraBasis* cam_ = nullptr;
  const TraceSettings* settings_ = nullptr;
  float timeSec_ = 0.0f;

  // Tile scheduling
  static constexpr int TILE = 16;
  int tilesX_ = 0, tilesY_ = 0, totalTiles_ = 0;
  std::atomic<int> nextTile_{0};
  std::atomic<int> tilesDone_{0};

  // Sync
  std::mutex mtx_;
  std::condition_variable cvStart_;
  std::condition_variable cvDone_;
  bool hasJob_ = false;
  bool stop_ = false;
};