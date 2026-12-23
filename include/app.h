#ifndef APP_H
#define APP_H

#include <SDL.h>
#include "chip8.h"

#define PIXEL_SCALE 15

#define SCREEN_WIDTH (DISPLAY_W*PIXEL_SCALE)
#define SCREEN_HEIGHT (DISPLAY_H*PIXEL_SCALE)

typedef struct{
    SDL_Window *window;
    SDL_Renderer *renderer;
    int running;
    Chip8 cpu;
} AppState;

void initSDL(AppState* state);
void cleanupSDL(AppState* state);
void frameStep(void* arg);

#endif