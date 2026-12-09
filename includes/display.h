#ifndef DISPLAY_H
#define DISPLAY_H

#include <SDL2/SDL.h>
#include "../includes/cpu.h"

// Windows Configuration
#define WINDOW_TITLE "YABCHIP-8 - Made by Pte Raies - All Rights NOT Reserved :)"
#define SCALE_FACTOR 10 // 64 * 10 = 640 & 32*10 = 320
#define WINDOW_HEIGHT (DISPLAY_HEIGHT * SCALE_FACTOR)
#define WINDOW_WIDTH (DISPLAY_WIDTH * SCALE_FACTOR)

// Color (ARGB)
#define COLOR_BG 0xFF000000 // Black
#define COLOR_FG 0xFFFFFFFF // White

typedef struct Display *t_display;

// SDL2 Initialisation Functions
t_display display_create(SDL_Renderer *renderer);
void display_destroy(t_display display);

// Screen Render Functions
void display_render(t_display display, t_chip8 chip8);

#endif // !DISPLAY_H
