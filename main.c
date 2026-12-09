#include "includes/audio.h"
#include "includes/cpu.h"
#include "includes/display.h"
#include "includes/keypad.h"
#include <stdint.h>
#include <stdlib.h>

#define TARGET_FPS 60
#define CYCLES_PER_FRAME 10 // 10 * 60 = 600 Hz CPU
#define FRAME_DELAY 1000 / TARGET_FPS

int main(int argc, char **argv) {

  t_chip8 chip8 = chip8_create();

  if (chip8 == NULL) {
    exit(EXIT_FAILURE);
  }

  if (!chip8_load_rom(chip8, argv[1])) {
    chip8_destroy(chip8);
    exit(EXIT_FAILURE);
  }

  SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO);

  SDL_Window *window = SDL_CreateWindow(
      WINDOW_TITLE, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
      WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);

  if (window == NULL) {
    fprintf(stderr, "SDL_CreateWindow error : %s\n", SDL_GetError());
    chip8_destroy(chip8);
    exit(EXIT_FAILURE);
  }

  SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

  if (renderer == NULL) {
    fprintf(stderr, "SDL_CreateRenderer error : %s\n", SDL_GetError());
    SDL_DestroyWindow(window);
    chip8_destroy(chip8);
    exit(EXIT_FAILURE);
  }

  t_display display = display_create(renderer);

  if (display == NULL) {
    chip8_destroy(chip8);
    exit(EXIT_FAILURE);
  }

  t_audio audio = init_audio();

  t_input_result running = INPUT_CONTINUE;

  while (running == INPUT_CONTINUE) {

    uint32_t frame_start = SDL_GetTicks();

    chip8_set_sprite_drawn_this_frame(chip8, false);

    running = handle_input(chip8);

    // Most games on CHIP8 can run at 600 instructions/second. So we need 10
    // cycles each frame (60 FPS * 10 cycles = 600 instructions/second)
    for (int i = 0; i < CYCLES_PER_FRAME; i++) {
      chip8_cycle(chip8);
    }

    chip8_update_timers(chip8);

    audio_update(audio, chip8);

    // Draw if necessary
    if (chip8_get_draw_flag(chip8)) {
      display_render(display, chip8);
      chip8_set_draw_flag(chip8, false);
    }

    // Limit FPS to 60
    uint32_t frame_time = SDL_GetTicks() - frame_start;
    if (frame_time < FRAME_DELAY) {
      SDL_Delay(FRAME_DELAY - frame_time);
    }
  }

  display_destroy(display);
  close_audio(audio);
  chip8_destroy(chip8);

  exit(EXIT_SUCCESS);
}
