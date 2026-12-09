#ifndef KEYPAD_H
#define KEYPAD_H

#include "cpu.h"
#include <SDL2/SDL_scancode.h>
#include <stdbool.h>

typedef enum {
    INPUT_CONTINUE,
    INPUT_BACK,
    INPUT_QUIT
} t_input_result;

int get_chip8_key(SDL_Scancode scancode);
t_input_result handle_input(t_chip8 chip8);

#endif // !KEYPAD_H
