#ifndef DISASM_VIEW_H
#define DISASM_VIEW_H

#include <SDL2/SDL.h>
#include <stdbool.h>

bool disasm_view_run(SDL_Renderer *renderer, const char *rom_path);

#endif // !DISASM_VIEW_H