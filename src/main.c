#include "app.h"

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

int main(int argc, char *argv[]){
    (void)argc;
    (void)argv;

    AppState state = {0};
    initSDL(&state);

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




