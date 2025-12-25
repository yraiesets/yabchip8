#include "../includes/display.h"
#include <SDL2/SDL.h>
#include <SDL_render.h>
#include <stdint.h>
#include <stdio.h>

struct Display {
  SDL_Window *windows;
  SDL_Renderer *renderer;
  SDL_Texture *texture;
  uint32_t pixels[DISPLAY_WIDTH * DISPLAY_HEIGHT];
};

t_display display_create(void) {
  t_display display = (t_display)malloc(sizeof(struct Display));

  if (display == NULL)
    return NULL;

  // Initialise SDL
  if (SDL_InitSubSystem(SDL_INIT_VIDEO | SDL_INIT_AUDIO) != 0) {
    fprintf(stderr, "SDL Init error : %s\n", SDL_GetError());
    free(display);
    return NULL;
  }

  // Window (contains) → Renderer (draws on) → Texture (displayed in) → Window

  // Create Windows
  display->windows = SDL_CreateWindow(WINDOW_TITLE, SDL_WINDOWPOS_CENTERED,
                                      SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH,
                                      WINDOW_HEIGHT, SDL_WINDOW_SHOWN);
  if (display->windows == NULL) {
    fprintf(stderr, "SDL_CreateWindow error: %s\n", SDL_GetError());
    SDL_Quit();
    free(display);
    return NULL;
  }

  // Create Renderer
  display->renderer =
      SDL_CreateRenderer(display->windows, -1, SDL_RENDERER_ACCELERATED);

  if (display->renderer == NULL) {
    fprintf(stderr, "SDL_CreateRenderer error : %s\n", SDL_GetError());
    SDL_DestroyWindow(display->windows);
    SDL_Quit();
    free(display);
    return NULL;
  }

  // Create texture (64*32, ARGB8888)
  display->texture = SDL_CreateTexture(
      display->renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING,
      DISPLAY_WIDTH, DISPLAY_HEIGHT);

  if (display->texture == NULL) {
    fprintf(stderr, "SDL_CreateTexture error : %s\n", SDL_GetError());
    SDL_DestroyRenderer(display->renderer);
    SDL_DestroyWindow(display->windows);
    SDL_Quit();
    free(display);
    return NULL;
  }

  // Pixels Buffer
  memset(display->pixels, 0, sizeof(display->pixels));

  return display;
}

void display_destroy(t_display display) {
  if (display != NULL) {
    SDL_DestroyTexture(display->texture);
    SDL_DestroyRenderer(display->renderer);
    SDL_DestroyWindow(display->windows);
    SDL_Quit();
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

  // Erase Renderer
  SDL_RenderClear(display->renderer);

  // Draw texture (stretch on full window)
  SDL_RenderCopy(display->renderer, display->texture, NULL, NULL);

  // Show
  SDL_RenderPresent(display->renderer);
}
