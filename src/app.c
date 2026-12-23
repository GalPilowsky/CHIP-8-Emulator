#include <stdio.h>
#include "app.h"
#include "chip8.h"

void initSDL(AppState* state){
    if(SDL_Init(SDL_INIT_VIDEO) < 0){
        printf("Error initializing SDL: %s\n", SDL_GetError());
        exit(1);
    }
    if((state->window = SDL_CreateWindow("CHIP-8 Emulator", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, SCREEN_WIDTH, SCREEN_HEIGHT, 0)) == NULL){
        printf("Error creating window: %s\n", SDL_GetError());
        SDL_Quit();
        exit(1);
    }
    
    if((state->renderer = SDL_CreateRenderer(state->window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC)) == NULL){
        printf("Error creating renderer: %s\n", SDL_GetError());
        SDL_DestroyWindow(state->window);
        SDL_Quit();
        exit(1);
    }

    state->running = 1;
    Chip8 cpu;
    chip8_init(&cpu);
    state->cpu = cpu;
}


void cleanupSDL(AppState* state){
    SDL_DestroyRenderer(state->renderer);
    SDL_DestroyWindow(state->window);
    SDL_Quit();
}


static void doInput(AppState* state){
    SDL_Event event;
    
    while(SDL_PollEvent(&event)){
        switch (event.type) {
            case SDL_QUIT:
                state->running=0;
                break;

            default:
                break;
            
        }
    }
}


void frameStep(void* arg){
    AppState* state = arg;
    doInput(state);

    SDL_SetRenderDrawColor(state->renderer, 0, 0, 0, 255);
    SDL_RenderClear(state->renderer);

    for(int i = 0; i < 10; ++i) chip8_cycle(&state->cpu);
    chip8_tick_timer(&state->cpu);
    

    SDL_SetRenderDrawColor(state->renderer, 51, 255, 102, 255);

    for (int y = 0; y < DISPLAY_H; ++y) {
        for (int x = 0; x < DISPLAY_W; ++x) {
            if (state->cpu.display[y * DISPLAY_W + x]) {
                SDL_Rect rect = {
                    x * PIXEL_SCALE,
                    y * PIXEL_SCALE,
                    PIXEL_SCALE,
                    PIXEL_SCALE
                };
                SDL_RenderFillRect(state->renderer, &rect);
            }
        }
    }
    
    SDL_RenderPresent(state->renderer);
}