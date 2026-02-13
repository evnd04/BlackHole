# blackhole_cpu — CPU Black Hole Ray Tracer (C++17 + SDL2)

A CPU-based black hole renderer that simulates gravitational lensing by bending rays toward the origin and visualizes a glowing accretion disk with a starfield background.

Built for laptops (including Apple Silicon) with performance-focused rendering and adaptive quality settings.

---

## Overview

Each pixel represents a ray that marches through a simplified gravitational field.

Ray behavior:

- If the ray enters the event horizon radius (Rs) → it is captured (rendered black).
- If the ray travels beyond a far radius (Rmax) → it escapes and samples the sky.
- Otherwise:
  - The ray direction is bent toward the origin using a Newton-like acceleration model.
  - The ray marches forward.
  - Accretion disk emission is accumulated when crossing the disk region.

After marching, color is processed using:

- Exposure
- ACES tonemapping
- Gamma correction (sRGB-style)

The result is a stylized but physically-inspired black hole visualization.

---

## Features

- CPU ray marching (no GPU required)
- Gravitational lensing simulation
- Accretion disk emission
- Starfield background
- Exposure + ACES tonemap + gamma pipeline
- Tile-based multithreading
- Persistent thread pool (no thread spawning per frame)
- Adaptive quality:
  - FAST while interacting
  - QUALITY when idle
- Render-rate cap during interaction
- FPS counter in window title

---

## Controls

Left Mouse Drag — Orbit camera  
Z — Zoom in  
X — Zoom out  
ESC — Quit  

---

## Requirements

- C++17 compatible compiler
- CMake
- SDL2
- (Recommended) pkg-config

---
## Build & Run

From the project root (where `CMakeLists.txt` is):

```bash
rm -rf build
cmake -B build -S .
cmake --build build -j
./build/blackhole_cpu
