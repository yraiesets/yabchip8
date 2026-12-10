#include "../includes/text.h"
#include "../includes/font8x8_basic.h"
#include <string.h>

void text_draw(SDL_Renderer *renderer, int x, int y, int scale, const char *str)
{

    for (const char *c = str; *c != '\0'; c++)
    {
        unsigned char ch = (unsigned char)(*c);

        // We ignore every ASCII character that is not in the font8x8_basic range
        if (ch > 127)
            ch = '?';

        for (int row = 0; row < FONT_SIZE; row++)
        {
            unsigned char bits = (unsigned char)font8x8_basic[ch][row];

            for (int col = 0; col < FONT_SIZE; col++)
            {
                // Bit 0 is at the most left
                if (bits & (1 << col))
                {
                    SDL_Rect pixel = {x + col * scale, y + row * scale, scale, scale};
                    SDL_RenderFillRect(renderer, &pixel);
                }
            }
        }

        x += FONT_SIZE * scale; // Next character
    }
}

int text_width(const char *str, int scale) {
    return (int)strlen(str) * FONT_SIZE * scale;
}