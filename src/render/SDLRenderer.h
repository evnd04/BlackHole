#pragma once
#include <SDL2/SDL.h>
#include <vector>
#include <cstdint>

class SDLRenderer {
public:
  bool init(const char* title, int winW, int winH);
  void shutdown();

  // Reads events. If left mouse is held, mouseDx/mouseDy accumulate drag delta.
  // wheel accumulates scroll wheel steps (unused now, but kept for compatibility).
  bool processEvents(bool& quit, float& mouseDx, float& mouseDy, float& wheel);

  // Present an ARGB8888 pixel buffer of size w*h, scaled to the window.
  void present(const std::vector<uint32_t>& argb, int w, int h);

  // Update window title (used for FPS counter).
  void setTitle(const char* title);

private:
  SDL_Window* window = nullptr;
  SDL_Renderer* renderer = nullptr;
  SDL_Texture* texture = nullptr;

  int texW = 0;
  int texH = 0;

  bool mouseDown = false;
  int lastX = 0;
  int lastY = 0;
};