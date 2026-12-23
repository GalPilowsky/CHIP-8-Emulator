#include <stdlib.h>
#include "app.h"
#include "chip8.h"

#ifdef __EMSCRIPTEN__
#include <emscripten.h>

static AppState *g_state = NULL;

EMSCRIPTEN_KEEPALIVE
int load_rom_web(const char *path) {
    if (!g_state) return 0;
    chip8_init(&g_state->cpu);
    return chip8_load_rom(&g_state->cpu, path);
}
#endif

int main(int argc, char *argv[]) {
    AppState state = {0};
    initSDL(&state);

#ifdef __EMSCRIPTEN__
    g_state = &state;
#endif

    if (chip8_load_rom(&state.cpu, argc > 1 ? argv[1] : "roms/Ibm.ch8") == 0) {
        cleanupSDL(&state);
        return 1;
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