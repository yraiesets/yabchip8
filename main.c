#include "includes/cpu.h"
#include "includes/display.h"
#include <SDL_events.h>
#include <SDL_timer.h>
#include <stdlib.h>

int main(int argc, char **argv) {

  t_chip8 chip8 = chip8_create();

  if (chip8 == NULL) {
    exit(EXIT_FAILURE);
  }

  if (!chip8_load_rom(chip8, argv[1])) {
    chip8_destroy(chip8);
    exit(EXIT_FAILURE);
  }

  t_display display = display_create();

  if (display == NULL) {
    chip8_destroy(chip8);
    exit(EXIT_FAILURE);
  }

  uint32_t frame_start = 0, frame_time = 0;
  const uint32_t FPS = 60;
  const uint32_t frame_delay = 1000 / FPS; // 60 FPS : One frame each 16 ms

  bool running = true;
  SDL_Event event;

  while (running) {

    while (SDL_PollEvent(&event)) {

      if (event.type == SDL_QUIT) {
        running = false;
      }
    }

    frame_start = SDL_GetTicks();

    // Most games on CHIP8 can run at 600 instructions/second. So we need 10
    // cycles each frame (60 FPS * 10 cycles = 600 instructions/second)
    for (int i = 0; i < 10; i++) {
      chip8_cycle(chip8);
    }

    // Draw if necessary
    if (chip8_get_draw_flag(chip8)) {
      display_render(display, chip8);
      chip8_set_draw_flag(chip8, false);
    }

    // Limit FPS to 60
    frame_time = SDL_GetTicks() - frame_start;
    if (frame_time < frame_delay) {
      SDL_Delay(frame_delay - frame_time);
    }
  }

  display_destroy(display);
  chip8_destroy(chip8);

  exit(EXIT_SUCCESS);
}
