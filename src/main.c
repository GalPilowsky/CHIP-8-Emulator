#include "app.h"
#include "chip8.h"

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

int main(int argc, char *argv[]){
    (void)argc;
    (void)argv;

    AppState state = {0};
    initSDL(&state);
    if(chip8_load_rom(&state.cpu, argc>1 ? argv[1] : "roms/test_opcode.ch8") == 0){
        cleanupSDL(&state);
        exit(1);
    }
    #ifdef __EMSCRIPTEN__
        emscripten_set_main_loop_arg(frameStep, &state, 0, 1);
    #else
        while (state.running) {
            frameStep(&state);
        }
    #endif

    cleanupSDL(&state);
    
    return 0;
}




