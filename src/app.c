#include <stdio.h>
#include "app.h"
#include "chip8.h"
#include <time.h>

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

    srand((unsigned)time(NULL));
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

static int map_key(SDL_Keycode key) {
    switch (key) {
        case SDLK_1: return 0x1;
        case SDLK_2: return 0x2;
        case SDLK_3: return 0x3;
        case SDLK_4: return 0xC;

        case SDLK_q: return 0x4;
        case SDLK_w: return 0x5;
        case SDLK_e: return 0x6;
        case SDLK_r: return 0xD;

        case SDLK_a: return 0x7;
        case SDLK_s: return 0x8;
        case SDLK_d: return 0x9;
        case SDLK_f: return 0xE;

        case SDLK_z: return 0xA;
        case SDLK_x: return 0x0;
        case SDLK_c: return 0xB;
        case SDLK_v: return 0xF;

        default:     return -1;
    }
}

static void doInput(AppState* state){
    SDL_Event event;
    
    while(SDL_PollEvent(&event)){
        switch (event.type) {
            case SDL_QUIT:
                state->running=0;
                break;
            
            case SDL_KEYDOWN:{
                if(event.key.keysym.sym == SDLK_ESCAPE){
                    state->running = 0;
                    break;
                }
                int key = map_key(event.key.keysym.sym);
                if(key >= 0){
                    state->cpu.keypad[key] = 1;
                }
                break;
            }
                

            case SDL_KEYUP:{
                int key = map_key(event.key.keysym.sym);
                if(key >= 0){
                    state->cpu.keypad[key] = 0;
                }
                break;

            }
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

    for(int y = 0; y<DISPLAY_H; ++y){
        for(int x = 0; x<DISPLAY_W; ++x){
            if(state->cpu.display[y*DISPLAY_W + x]){
                SDL_Rect rect = {x*PIXEL_SCALE, y*PIXEL_SCALE, PIXEL_SCALE, PIXEL_SCALE};
                SDL_RenderFillRect(state->renderer, &rect);
            }
        }   
    }

    SDL_RenderPresent(state->renderer);
}
