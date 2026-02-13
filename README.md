# Black Hole Ray Tracer (CPU, C++ / SDL2)

A lightweight **CPU-based black hole “visual simulation”** that ray-marches through a simple gravitational bending field to produce **gravitational lensing** and a stylized **accretion disk**. Designed to run smoothly on laptops (including Apple Silicon) with an adaptive quality mode for interaction.

## Features

- **CPU ray marcher** with gravitational bending (Newton-like approximation)
- **Event horizon capture** (black interior)
- **Accretion disk emission** (glowing ring)
- **Starfield / sky background**
- **Cinematic color pipeline**
  - Exposure control
  - ACES tonemapping
  - sRGB gamma
- **Performance-focused rendering**
  - Persistent **thread pool** (no thread creation every frame)
  - Tile-based parallelism
  - Adaptive quality: **FAST** while interacting, **QUALITY** while idle
  - Render-rate cap while interacting (prevents trackpad input spam)
- **FPS counter** displayed in the window title

---

## Controls

- **Left Mouse Drag**: Orbit camera
- **Z**: Zoom in
- **X**: Zoom out
- **ESC**: Quit

---

## Project Structure

