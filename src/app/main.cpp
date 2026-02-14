#include <vector>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <algorithm>
#include <SDL2/SDL.h>

#include "render/SDLRenderer.h"
#include "ray/RayTracer.h"
#include "physics/Scene.h"
#include "app/Camera.h"

int main(int argc, char** argv) {
    (void)argc; (void)argv;

    SDLRenderer sdl;
    if(!sdl.init("Black Hole Ray Tracer", 1100, 700)) return 1;

    // FAST but still nice-looking (16:9)
    const int W = 384;
    const int H = 216;

    // --- Scene (aesthetic baseline) ---
    Scene scene;
    scene.bh.params().Rs   = 1.0f;
    scene.bh.params().GM   = 0.72f;
    scene.bh.params().Rmax = 80.0f;

    scene.disk.p.enabled   = true;
    scene.disk.p.innerR    = 2.2f;
    scene.disk.p.outerR    = 11.0f;
    scene.disk.p.intensity = 1.6f;

    // QUALITY baseline (cheaper than before)
    TraceSettings quality;
    quality.steps    = 170;   // was 220
    quality.ds       = 0.14f; // was 0.12
    quality.vignette = true;
    quality.aaSamples = 4;
    quality.hazeEnabled = true;
    quality.hazeStrength = 0.22f;

    // FAST while interacting (much cheaper)
    TraceSettings fast = quality;
    fast.steps = 90;
    fast.ds    = 0.20f;
    fast.aaSamples = 1;
    fast.hazeStrength = 0.14f;

    Camera cam;
    cam.zoomSpeed = 1.8f;

    RayTracer tracer;

    std::vector<uint32_t> frameBuffer;
    frameBuffer.assign((size_t)W * (size_t)H, 0xFF000000);

    bool quit = false;

    uint32_t lastTicks = SDL_GetTicks();

    // FPS counter
    uint32_t fpsLast = SDL_GetTicks();
    uint32_t frames = 0;

    bool forceFirstRender = true;

    auto t0 = std::chrono::high_resolution_clock::now();

    // Cap render rate while interacting (lower cap = much less lag)
    static uint32_t lastInteractiveRenderTicks = 0;
    const uint32_t interactiveIntervalMs = 50; // ~20 FPS while dragging/zooming

    while(!quit){
        uint32_t nowTicks = SDL_GetTicks();
        float dt = (nowTicks - lastTicks) / 1000.0f;
        lastTicks = nowTicks;

        float mdx = 0.0f, mdy = 0.0f, wheel = 0.0f;
        sdl.processEvents(quit, mdx, mdy, wheel);
        if (quit) break;

        const Uint8* keys = SDL_GetKeyboardState(nullptr);
        if (keys[SDL_SCANCODE_ESCAPE]) quit = true;
        if (quit) break;

        bool interacting = false;

        if(mdx != 0.0f || mdy != 0.0f){
        cam.orbit(mdx, mdy);
        interacting = true;
        }

        if(keys[SDL_SCANCODE_Z]){
        cam.zoomIn(dt);
        interacting = true;
        }
        if(keys[SDL_SCANCODE_X]){
        cam.zoomOut(dt);
        interacting = true;
        }

        // Idle refresh so twinkle remains visible
        bool periodicIdleRender = false;
        static uint32_t lastIdleRender = 0;
        if (!interacting && (SDL_GetTicks() - lastIdleRender) > 300){
        periodicIdleRender = true;
        lastIdleRender = SDL_GetTicks();
        }

        bool needsRender = forceFirstRender || interacting || periodicIdleRender;

        auto t1 = std::chrono::high_resolution_clock::now();
        float timeSec = std::chrono::duration<float>(t1 - t0).count();

        CameraBasis basis = cam.basis();
        const TraceSettings& activeSettings = interacting ? fast : quality;

        // Cap render rate while interacting
        bool allowedToRender = true;
        if (interacting) {
        uint32_t nowMs = SDL_GetTicks();
        if (nowMs - lastInteractiveRenderTicks < interactiveIntervalMs) {
            allowedToRender = false;
        } else {
            lastInteractiveRenderTicks = nowMs;
        }
        }

        if (needsRender && allowedToRender){
        tracer.render(frameBuffer, W, H, scene, basis, activeSettings, timeSec);
        forceFirstRender = false;
        }

        sdl.present(frameBuffer, W, H);

        frames++;
        uint32_t now = SDL_GetTicks();
        if (now - fpsLast >= 500){
        float fps = frames * 1000.0f / float(now - fpsLast);
        fpsLast = now;
        frames = 0;

        char title[180];
        std::snprintf(
            title, sizeof(title),
            "Black Hole Ray Tracer | %.1f FPS | %s (%dx%d)",
            fps,
            interacting ? "FAST" : "QUALITY",
            W, H
        );
        sdl.setTitle(title);
        }
    }
    sdl.shutdown();
    return 0;
}