#ifndef MENU_H
#define MENU_H

#include <SDL2/SDL.h>

#define ROM_PATH_LEN 256
#define MAX_ROMS 128

typedef enum {
    MODE_EMULATOR,
    MODE_DISASSEMBLER
} t_mode;

typedef enum {
    MENU_START,
    MENU_QUIT
} t_menu_result;

t_menu_result menu_run(SDL_Renderer *renderer, char rom[][ROM_PATH_LEN], int rom_count, int *rom_index, t_mode *mode);

#endif // MENU_H