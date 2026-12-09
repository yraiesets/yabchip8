#include "../includes/display.h"
#include <SDL2/SDL.h>
#include <SDL_render.h>
#include <stdint.h>
#include <stdio.h>

struct Display {
  SDL_Renderer *renderer;
  SDL_Texture *texture;
  uint32_t pixels[DISPLAY_WIDTH * DISPLAY_HEIGHT];
};

t_display display_create(SDL_Renderer *renderer) {

  t_display display = (t_display)malloc(sizeof(struct Display));

  if (display == NULL)
    return NULL;

  // Register the renderer
  display->renderer = renderer;

  // Create texture (64*32, ARGB8888)
  display->texture = SDL_CreateTexture(
      display->renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING,
      DISPLAY_WIDTH, DISPLAY_HEIGHT);

  if (display->texture == NULL) {
    fprintf(stderr, "SDL_CreateTexture error : %s\n", SDL_GetError());
    free(display);
    return NULL;
  }

  // Pixels Buffer -> all pixels are 0
  memset(display->pixels, 0, sizeof(display->pixels));

  return display;
}

void display_destroy(t_display display) {
  if (display != NULL) {
    SDL_DestroyTexture(display->texture);
    free(display);
  }
}

void display_render(t_display display, t_chip8 chip8) {

  uint8_t *chip8_display = chip8_get_display(chip8);

  // Convert buffer 0/1 en pixels
  for (int i = 0; i < DISPLAY_WIDTH * DISPLAY_HEIGHT; i++) {
    display->pixels[i] = chip8_display[i] ? COLOR_FG : COLOR_BG;
  }

  // Update Texture
  SDL_UpdateTexture(display->texture, NULL, display->pixels,
                    DISPLAY_WIDTH * sizeof(uint32_t));

  SDL_SetRenderDrawColor(display->renderer, 0, 0, 0, 255); // Black

  // Erase Renderer
  SDL_RenderClear(display->renderer);

  // Draw texture (stretch on full window)
  SDL_RenderCopy(display->renderer, display->texture, NULL, NULL);

  // Show
  SDL_RenderPresent(display->renderer);
}
