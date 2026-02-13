#include "ray/RayTracer.h"
#include "ray/Sky.h"

#include <algorithm>
#include <cmath>

// --------- Color helpers (cinematic look) ---------
static inline float saturate(float x){
  return (x < 0.0f) ? 0.0f : (x > 1.0f ? 1.0f : x);
}

static inline float tonemapACES1(float x){
  // ACES approximation per channel
  const float a = 2.51f;
  const float b = 0.03f;
  const float c = 2.43f;
  const float d = 0.59f;
  const float e = 0.14f;
  float num = x * (a * x + b);
  float den = x * (c * x + d) + e;
  return saturate(num / den);
}

static inline float toSRGB1(float x){
  // gamma 2.2 (simple, fast)
  return std::pow(saturate(x), 1.0f / 2.2f);
}

static Vec3 tonemapAndGamma(Vec3 c){
  c.x = toSRGB1(tonemapACES1(c.x));
  c.y = toSRGB1(tonemapACES1(c.y));
  c.z = toSRGB1(tonemapACES1(c.z));
  return c;
}

// --------- Per-ray tracing ---------
static Vec3 traceOne(
  const Ray& ray,
  const Scene& scene,
  const TraceSettings& s,
  float timeSec
){
  Vec3 pos = ray.origin;
  Vec3 dir = ray.dir;

  Vec3 col{0,0,0};

  for (int i=0; i<s.steps; i++){
    if (scene.bh.captured(pos)) return {0,0,0};

    if (scene.bh.escaped(pos)) {
      col += sampleSky(dir, timeSec);
      return col;
    }

    Vec3 acc = scene.bh.bendAccel(pos);
    dir = normalize(dir + acc * s.ds);

    Vec3 nextPos = pos + dir * s.ds;

    col += scene.disk.sampleSegment(pos, nextPos, dir);

    pos = nextPos;
  }

  col += sampleSky(dir, timeSec);
  return col;
}

// --------- Thread pool setup ---------
RayTracer::RayTracer(){
  threads_ = (int)std::thread::hardware_concurrency();
  if (threads_ <= 0) threads_ = 8;

  // Cap threads for smoother behavior on macOS laptops
  threads_ = std::min(threads_, 8);

  pool_.reserve((size_t)threads_);
  for (int i=0; i<threads_; i++){
    pool_.emplace_back(&RayTracer::workerLoop, this);
  }
}

RayTracer::~RayTracer(){
  {
    std::lock_guard<std::mutex> lock(mtx_);
    stop_ = true;
    hasJob_ = true; // wake them
  }
  cvStart_.notify_all();
  for (auto& t : pool_) t.join();
}

void RayTracer::workerLoop(){
  while (true){
    {
      std::unique_lock<std::mutex> lock(mtx_);
      cvStart_.wait(lock, [&]{ return hasJob_; });
      if (stop_) return;
    }

    while (true){
      int t = nextTile_.fetch_add(1);
      if (t >= totalTiles_) break;

      int ty = t / tilesX_;
      int tx = t % tilesX_;

      int x0 = tx * TILE;
      int y0 = ty * TILE;
      int x1 = std::min(x0 + TILE, w_);
      int y1 = std::min(y0 + TILE, h_);

      for (int y = y0; y < y1; y++){
        float ndcY = ((y + 0.5f) - 0.5f*h_) / (float)h_;

        for (int x = x0; x < x1; x++){
          float ndcX = ((x + 0.5f) - 0.5f*w_) / (float)h_;

          Vec3 rd = normalize(
            cam_->forward +
            cam_->right * (ndcX * cam_->tanHalfFovY) +
            cam_->up    * (ndcY * cam_->tanHalfFovY)
          );

          Ray r{cam_->pos, rd};
          Vec3 c = traceOne(r, *scene_, *settings_, timeSec_);

          // Simple vignette
          if (settings_->vignette){
            float v = 1.0f - std::min(1.0f, (ndcX*ndcX + ndcY*ndcY) * 0.9f);
            c *= (0.2f + 0.8f * v);
          }

          // ---- CINEMATIC COLOR ----
          // Exposure is your "artist knob"
          c *= 1.25f;

          // Tonemap + gamma -> looks much more photographic
          c = tonemapAndGamma(c);

          (*out_)[(size_t)y * (size_t)w_ + (size_t)x] = packRGB(c.x, c.y, c.z);
        }
      }
    }

    int done = tilesDone_.fetch_add(1) + 1;
    if (done >= threads_){
      std::lock_guard<std::mutex> lock(mtx_);
      hasJob_ = false;
      cvDone_.notify_one();
    }
  }
}

void RayTracer::render(
  std::vector<uint32_t>& outARGB,
  int w, int h,
  const Scene& scene,
  const CameraBasis& cam,
  const TraceSettings& settings,
  float timeSec
){
  outARGB.resize((size_t)w * (size_t)h);

  {
    std::lock_guard<std::mutex> lock(mtx_);
    out_ = &outARGB;
    w_ = w; h_ = h;
    scene_ = &scene;
    cam_ = &cam;
    settings_ = &settings;
    timeSec_ = timeSec;

    tilesX_ = (w + TILE - 1) / TILE;
    tilesY_ = (h + TILE - 1) / TILE;
    totalTiles_ = tilesX_ * tilesY_;

    nextTile_.store(0);
    tilesDone_.store(0);
    hasJob_ = true;
  }

  cvStart_.notify_all();

  std::unique_lock<std::mutex> lock(mtx_);
  cvDone_.wait(lock, [&]{ return !hasJob_; });
}