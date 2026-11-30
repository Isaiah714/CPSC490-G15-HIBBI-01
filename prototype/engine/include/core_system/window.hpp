#pragma once

#include <SDL3/SDL.h>

namespace Window {
  extern SDL_Window * window;
  extern SDL_GLContext glContext;

  void createWindow(SDL_Window ** window, SDL_GLContext & glContext, int height = 600, int width = 800);
};