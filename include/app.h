#ifndef APP_H
#define APP_H

#include <SDL.h>

#define SCREEN_WIDTH 1280
#define SCREEN_HEIGHT 720

typedef struct{
    SDL_Window *window;
    SDL_Renderer *renderer;
    int running;
} AppState;

void initSDL(AppState* state);
void cleanupSDL(AppState* state);
void frameStep(void* arg);

#endif