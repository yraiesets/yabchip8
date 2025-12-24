#include "../includes/cpu.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

struct chip8 {
  uint8_t memory[MEMORY_SIZE];
  uint8_t registers[NUM_REGISTERS];
  uint8_t display[DISPLAY_WIDTH * DISPLAY_HEIGHT];
  uint8_t keypad[NUM_KEYS];
  uint8_t delay_timer;
  uint8_t sound_timer;
  uint8_t key_register;
  uint8_t stack_pointer;
  uint16_t index_register;
  uint16_t program_counter;
  uint16_t stack[STACK_SIZE];
  bool draw_flag;
  bool waiting_for_key_register;
};

t_chip8 chip8_create(void) {
  t_chip8 chip8 = (t_chip8)malloc(sizeof(struct chip8));

  if (chip8 != NULL) {
    chip8_reset(chip8);
    srand((unsigned int)time(NULL));
  }

  return chip8;
}

void chip8_destroy(t_chip8 chip8) { free(chip8); }

void chip8_reset(t_chip8 chip8) {
  memset(chip8->memory, 0, MEMORY_SIZE * sizeof(uint8_t));
  memset(chip8->registers, 0, NUM_REGISTERS * sizeof(uint8_t));
  memset(chip8->display, 0, (DISPLAY_WIDTH * DISPLAY_HEIGHT) * sizeof(uint8_t));
  memset(chip8->keypad, 0, NUM_KEYS * sizeof(uint8_t));
  memset(chip8->stack, 0, STACK_SIZE * sizeof(uint16_t));

  chip8->stack_pointer = 0;
  chip8->index_register = 0;
  chip8->program_counter = ROM_START;
  chip8->delay_timer = 0;
  chip8->sound_timer = 0;
  chip8->key_register = 0;
  chip8->draw_flag = false;
  chip8->waiting_for_key_register = false;

  memcpy(&chip8->memory[FONTSET_START], fontset, FONTSET_SIZE);
}

bool chip8_load_rom(t_chip8 chip8, const char *filename) {
  FILE *rom = fopen(filename, "rb");

  if (rom == NULL) {
    fprintf(stderr, "Error : failed to open rom %s\n", filename);
    return false;
  }

  // Get rom size
  fseek(rom, 0, SEEK_END);
  size_t rom_size = ftell(rom);
  rewind(rom);

  const size_t bytes_read =
      fread(&chip8->memory[ROM_START], sizeof(uint8_t), rom_size, rom);

  return bytes_read == rom_size;
}

void chip8_update_timers(t_chip8 chip8) {
  if (chip8->delay_timer > 0)
    chip8->delay_timer--;
  if (chip8->sound_timer > 0)
    chip8->delay_timer--;
}

void chip8_cycle(t_chip8 chip8) {

  // Fetch : opcodes are 2 bytes. Need to merge
  uint16_t opcode = (chip8->memory[chip8->program_counter] << 8) |
                    chip8->memory[chip8->program_counter + 1];

  // Advance program_counter
  chip8->program_counter += 2;

  // Decode
}
