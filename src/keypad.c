#include "../includes/keypad.h"
#include <SDL_events.h>
#include <SDL_scancode.h>

int get_chip8_key(SDL_Scancode scancode) {
  switch (scancode) {
  case SDL_SCANCODE_1:
    return 0x1;
  case SDL_SCANCODE_2:
    return 0x2;
  case SDL_SCANCODE_3:
    return 0x3;
  case SDL_SCANCODE_4:
    return 0xC;
  case SDL_SCANCODE_Q:
    return 0x4;
  case SDL_SCANCODE_W:
    return 0x5;
  case SDL_SCANCODE_E:
    return 0x6;
  case SDL_SCANCODE_R:
    return 0xD;
  case SDL_SCANCODE_A:
    return 0x7;
  case SDL_SCANCODE_S:
    return 0x8;
  case SDL_SCANCODE_D:
    return 0x9;
  case SDL_SCANCODE_F:
    return 0xE;
  case SDL_SCANCODE_Z:
    return 0xA;
  case SDL_SCANCODE_X:
    return 0x0;
  case SDL_SCANCODE_C:
    return 0xB;
  case SDL_SCANCODE_V:
    return 0xF;
  default:
    return -1;
  }
}

t_input_result handle_input(t_chip8 chip8) {

  SDL_Event event;

  while (SDL_PollEvent(&event)) {
    switch (event.type) {

    case SDL_QUIT:
      return INPUT_QUIT;

    case SDL_KEYDOWN: {
      int key = get_chip8_key(event.key.keysym.scancode);
      if (key != -1)
        chip8_get_keypad(chip8)[key] = 1;
      if (event.key.keysym.scancode == SDL_SCANCODE_ESCAPE)
        return INPUT_BACK;
    } break;

    case SDL_KEYUP: {
      int key = get_chip8_key(event.key.keysym.scancode);
      if (key != -1) {
        chip8_get_keypad(chip8)[key] = 0;
        chip8_key_pressed(chip8, key);
      }
    } break;
    }
  }

  return INPUT_CONTINUE;
}
