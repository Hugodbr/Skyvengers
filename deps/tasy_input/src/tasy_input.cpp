#include "tasy_input.hpp"
#include <SDL3/SDL.h>

void my_awesome_sdl_function(void) {
    SDL_Init(SDL_INIT_EVENTS);
    SDL_CreateWindow("My Awesome Window", 400, 400, SDL_WINDOW_FULLSCREEN);
}