#include "includes/audio.h"
#include "includes/cpu.h"
#include "includes/disasm_view.h"
#include "includes/display.h"
#include "includes/keypad.h"
#include "includes/menu.h"
#include "includes/romlist.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define TARGET_FPS 60
#define CYCLES_PER_FRAME 10
#define FRAME_DELAY 1000 / TARGET_FPS

static t_input_result run_emulator(t_chip8 chip8, t_display display,
                                   t_audio audio, const char *rom_path)
{

  chip8_reset(chip8);

  if (!chip8_load_rom(chip8, rom_path))
    return INPUT_BACK;

  display_render(display, chip8);

  t_input_result input = INPUT_CONTINUE;

  while (input == INPUT_CONTINUE)
  {

    uint32_t frame_start = SDL_GetTicks();

    chip8_set_sprite_drawn_this_frame(chip8, false);

    input = handle_input(chip8);

    for (int i = 0; i < CYCLES_PER_FRAME; i++)
    {
      chip8_cycle(chip8);
    }

    chip8_update_timers(chip8);

    audio_update(audio, chip8);

    if (chip8_get_draw_flag(chip8))
    {
      display_render(display, chip8);
      chip8_set_draw_flag(chip8, false);
    }

    uint32_t frame_time = SDL_GetTicks() - frame_start;
    if (frame_time < FRAME_DELAY)
    {
      SDL_Delay(FRAME_DELAY - frame_time);
    }
  }

  chip8_reset(chip8);
  audio_update(audio, chip8);

  return input;
}

int main(int argc, char **argv)
{

  if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) != 0)
  {
    fprintf(stderr, "SDL Init error : %s\n", SDL_GetError());
    exit(EXIT_FAILURE);
  }

  SDL_Window *window = SDL_CreateWindow(
      WINDOW_TITLE, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
      WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);

  if (window == NULL)
  {
    fprintf(stderr, "SDL_CreateWindow error : %s\n", SDL_GetError());
    SDL_Quit();
    exit(EXIT_FAILURE);
  }

  SDL_Renderer *renderer =
      SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

  if (renderer == NULL)
  {
    fprintf(stderr, "SDL_CreateRenderer error : %s\n", SDL_GetError());
    SDL_DestroyWindow(window);
    SDL_Quit();
    exit(EXIT_FAILURE);
  }

  t_display display = display_create(renderer);

  if (display == NULL)
  {
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    exit(EXIT_FAILURE);
  }

  t_chip8 chip8 = chip8_create();

  if (chip8 == NULL)
  {
    display_destroy(display);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    exit(EXIT_FAILURE);
  }

  t_audio audio = init_audio();

  char roms[MAX_ROMS][ROM_PATH_LEN];
  int rom_count = 0;

  if (argc > 1)
    snprintf(roms[rom_count++], ROM_PATH_LEN, "%s", argv[1]);

  rom_count = romlist_scan("roms", roms, rom_count, 3);
  romlist_sort(roms, rom_count);

  int rom_index = 0;
  if (argc > 1)
  {
    rom_index = romlist_find(roms, rom_count, argv[1]);
    if (rom_index < 0)
      rom_index = 0;
  }

  t_mode mode = MODE_EMULATOR;
  bool running = true;

  while (running && menu_run(renderer, roms, rom_count, &rom_index, &mode) ==
                        MENU_START)
  {

    if (mode == MODE_EMULATOR)
      running = run_emulator(chip8, display, audio, roms[rom_index]) !=
                INPUT_QUIT;
    else
      running = disasm_view_run(renderer, roms[rom_index]);
  }

  display_destroy(display);
  close_audio(audio);
  chip8_destroy(chip8);
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();

  exit(EXIT_SUCCESS);
}