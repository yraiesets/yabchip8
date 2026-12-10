#ifndef TEXT_H
#define TEXT_H

#include <SDL2/SDL.h>

#define FONT_SIZE 8 // Each character is 8x8 pixels

void text_draw(SDL_Renderer *renderer, int x, int y, int scale, const char *str);
int text_width(const char *str, int scale);

#endif // !TEXT_H