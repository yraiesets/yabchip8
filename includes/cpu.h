#ifndef CPU_H
#define CPU_H

#include <stdbool.h>
#include <stdint.h>

#define MEMORY_SIZE 4096
#define DISPLAY_WIDTH 64
#define DISPLAY_HEIGHT 32
#define STACK_SIZE 16
#define NUM_REGISTERS 16
#define NUM_KEYS 16
#define FONTSET_SIZE 80
#define FONTSET_START 0x50
#define ROM_START 0x200

typedef struct chip8 *t_chip8;

static const uint8_t fontset[FONTSET_SIZE] = {
    0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
    0x20, 0x60, 0x20, 0x20, 0x70, // 1
    0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
    0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
    0x90, 0x90, 0xF0, 0x10, 0x10, // 4
    0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
    0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
    0xF0, 0x10, 0x20, 0x40, 0x40, // 7
    0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
    0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
    0xF0, 0x90, 0xF0, 0x90, 0x90, // A
    0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
    0xF0, 0x80, 0x80, 0x80, 0xF0, // C
    0xE0, 0x90, 0x90, 0x90, 0xE0, // D
    0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
    0xF0, 0x80, 0xF0, 0x80, 0x80  // F
};

t_chip8 chip8_create(void);
void chip8_destroy(t_chip8 chip8);
void chip8_reset(t_chip8 chip8);
bool chip8_load_rom(t_chip8 chip8, const char *filename);
void chip8_cycle(t_chip8 chip8);
void chip8_update_timers(t_chip8 chip8);
void chip8_draw_sprite(t_chip8 chip8, uint8_t x_pos, uint8_t y_pos,
                       uint8_t height);
uint8_t *chip8_get_display(t_chip8 chip8);
uint8_t *chip8_get_keypad(t_chip8 chip8);
uint8_t chip8_get_sound_timer(t_chip8 chip8);
bool chip8_get_draw_flag(t_chip8 chip8);
void chip8_set_draw_flag(t_chip8 chip8, bool flag);
void chip8_key_pressed(t_chip8 chip8, uint8_t key);
void chip8_set_sprite_drawn_this_frame(t_chip8 chip8, bool flag);
#endif // !CPU_H
