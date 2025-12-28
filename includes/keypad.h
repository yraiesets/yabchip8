#ifndef KEYPAD_H
#define KEYPAD_H

#include "cpu.h"
#include <SDL2/SDL_scancode.h>
#include <stdbool.h>

int get_chip8_key(SDL_Scancode scancode);
bool handle_input(t_chip8 chip8);

#endif // !KEYPAD_H
