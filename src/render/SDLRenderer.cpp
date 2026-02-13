#include "render/SDLRenderer.h"
#include <iostream>
#include <cstring> // for std::memcpy

bool SDLRenderer::init(const char* title, int winW, int winH){
  if (SDL_Init(SDL_INIT_VIDEO) != 0){
    std::cerr << "SDL_Init failed: " << SDL_GetError() << "\n";
    return false;
  }

  window = SDL_CreateWindow(title, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                            winW, winH, SDL_WINDOW_RESIZABLE);
  if (!window){
    std::cerr << "CreateWindow failed: " << SDL_GetError() << "\n";
    return false;
  }

  // Try accelerated renderer first, fallback to software if needed.
  renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
  if (!renderer){
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_SOFTWARE);
  }
  if (!renderer){
    std::cerr << "CreateRenderer failed: " << SDL_GetError() << "\n";
    return false;
  }

  SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE);
  return true;
}

void SDLRenderer::shutdown(){
  if (texture) SDL_DestroyTexture(texture);
  if (renderer) SDL_DestroyRenderer(renderer);
  if (window) SDL_DestroyWindow(window);
  SDL_Quit();
}

void SDLRenderer::setTitle(const char* title){
  if (window) SDL_SetWindowTitle(window, title);
}

bool SDLRenderer::processEvents(bool& quit, float& mouseDx, float& mouseDy, float& wheel){
  mouseDx = mouseDy = 0.0f;
  wheel = 0.0f;

  SDL_Event e;
  while (SDL_PollEvent(&e)){
    if (e.type == SDL_QUIT) quit = true;

    if (e.type == SDL_MOUSEBUTTONDOWN && e.button.button == SDL_BUTTON_LEFT){
      mouseDown = true;
      lastX = e.button.x; lastY = e.button.y;
    }
    if (e.type == SDL_MOUSEBUTTONUP && e.button.button == SDL_BUTTON_LEFT){
      mouseDown = false;
    }
    if (e.type == SDL_MOUSEMOTION && mouseDown){
      int x = e.motion.x, y = e.motion.y;
      mouseDx += float(x - lastX);
      mouseDy += float(y - lastY);
      lastX = x; lastY = y;
    }
    if (e.type == SDL_MOUSEWHEEL){
      wheel += (float)e.wheel.y;
    }
  }
  return true;
}

void SDLRenderer::present(const std::vector<uint32_t>& argb, int w, int h){
  // (Re)create texture if resolution changed
  if (!texture || w != texW || h != texH){
    if (texture) SDL_DestroyTexture(texture);
    texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888,
                                SDL_TEXTUREACCESS_STREAMING, w, h);
    texW = w; texH = h;
  }

  void* pixels = nullptr;
  int pitch = 0;
  SDL_LockTexture(texture, nullptr, &pixels, &pitch);

  const uint8_t* src = (const uint8_t*)argb.data();
  uint8_t* dst = (uint8_t*)pixels;

  for (int y=0; y<h; y++){
    std::memcpy(dst + y*pitch, src + y*w*4, (size_t)w*4);
  }

  SDL_UnlockTexture(texture);

  SDL_RenderClear(renderer);

  int ww, wh;
  SDL_GetWindowSize(window, &ww, &wh);
  SDL_Rect dstRect{0,0,ww,wh};
  SDL_RenderCopy(renderer, texture, nullptr, &dstRect);

  SDL_RenderPresent(renderer);
}