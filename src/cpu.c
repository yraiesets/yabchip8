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
  bool sprite_drawn_this_frame;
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
  chip8->sprite_drawn_this_frame = false;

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

  fclose(rom);

  return bytes_read == rom_size;
}

void chip8_update_timers(t_chip8 chip8) {
  if (chip8->delay_timer > 0)
    chip8->delay_timer--;
  if (chip8->sound_timer > 0)
    chip8->sound_timer--;
}

void chip8_draw_sprite(t_chip8 chip8, uint8_t x_pos, uint8_t y_pos,
                       uint8_t height) {

  if (chip8->sprite_drawn_this_frame) {
    chip8->program_counter -= 2;
    return;
  }

  // Wrapping
  x_pos %= DISPLAY_WIDTH;
  y_pos %= DISPLAY_HEIGHT;

  // Flag Collision Reset
  chip8->registers[0xF] = 0;

  // Draw each line of the sprite
  for (int row = 0; row < height; row++) {
    int y = y_pos + row;

    // Stop if we are out of the screen
    if (y >= DISPLAY_HEIGHT)
      break;

    // Get spryte byte for the line
    uint8_t sprite_byte = chip8->memory[chip8->index_register + row];

    // For every pixels of the line (8 pixels = 8 bits)
    for (int col = 0; col < 8; col++) {
      int x = x_pos + col;

      // Clip (ignored if off screen)
      if (x >= DISPLAY_WIDTH)
        continue;

      // Extract bit from byte (MSB first - so the 7....0)
      uint8_t sprite_pixel = (sprite_byte >> (7 - col)) & 0x1;

      // If sprite is on
      if (sprite_pixel) {
        // Convert (x, y) coordinates to 1D index (skip y rows + x pixels)
        int display_index = y * DISPLAY_WIDTH + x;

        // Collision detection : if pixel is alrady on
        if (chip8->display[display_index] == 1)
          chip8->registers[0xF] = 1; // Collision

        chip8->display[display_index] ^= 1;
      }
    }
  }

  // Signal that we need to draw again
  chip8->draw_flag = true;
  chip8->sprite_drawn_this_frame = true;
}

void chip8_cycle(t_chip8 chip8) {

  // If we wait for a keytouch (Fx0A)
  if (chip8->waiting_for_key_register)
    return;

  // Fetch : opcodes are 2 bytes. Need to merge
  uint16_t opcode = (chip8->memory[chip8->program_counter] << 8) |
                    chip8->memory[chip8->program_counter + 1];

  // Advance program_counter
  chip8->program_counter += 2;

  // Decode
  uint8_t instruction_nibble = (opcode >> 12) & 0x0F;
  uint16_t nnn = opcode & 0x0FFF;
  uint8_t x = (opcode >> 8) & 0x0F;
  uint8_t y = (opcode >> 4) & 0x0F;
  uint8_t kk = opcode & 0x00FF;
  uint8_t nibble = opcode & 0x000F;

  // Execute
  switch (instruction_nibble) {

  case 0x0:
    if (opcode == 0x00E0)
      memset(chip8->display, 0,
             (DISPLAY_HEIGHT * DISPLAY_WIDTH) * sizeof(uint8_t));

    else if (opcode == 0x00EE) {
      chip8->stack_pointer--;
      chip8->program_counter = chip8->stack[chip8->stack_pointer];
    }
    break;

  case 0x1:
    chip8->program_counter = nnn;
    break;

  case 0x2:
    chip8->stack[chip8->stack_pointer] = chip8->program_counter;
    chip8->stack_pointer++;
    chip8->program_counter = nnn;
    break;

  case 0x3:
    if (chip8->registers[x] == kk)
      chip8->program_counter += 2;
    break;

  case 0x4:
    if (chip8->registers[x] != kk)
      chip8->program_counter += 2;
    break;

  case 0x5:
    if (chip8->registers[x] == chip8->registers[y])
      chip8->program_counter += 2;
    break;

  case 0x6:
    chip8->registers[x] = kk;
    break;

  case 0x7:
    chip8->registers[x] += kk;
    break;

  case 0x8: {
    switch (nibble) {
    case 0x0:
      chip8->registers[x] = chip8->registers[y];
      break;
    case 0x1:
      chip8->registers[x] |= chip8->registers[y];
      chip8->registers[0xF] = 0;
      break;
    case 0x2:
      chip8->registers[x] &= chip8->registers[y];
      chip8->registers[0xF] = 0;
      break;
    case 0x3:
      chip8->registers[x] ^= chip8->registers[y];
      chip8->registers[0xF] = 0;
      break;
    case 0x4: {
      uint16_t sum = chip8->registers[x] + chip8->registers[y];
      chip8->registers[x] = sum & 0x00FF;
      chip8->registers[0xF] = (sum > 255) ? 1 : 0;
    } break;
    case 0x5: {
      uint8_t vx = chip8->registers[x];
      uint8_t vy = chip8->registers[y];
      chip8->registers[x] = vx - vy;
      chip8->registers[0xF] = (vx >= vy) ? 1 : 0;
    } break;
    case 0x6: {
      uint8_t lsb = chip8->registers[y] & 0x01;
      chip8->registers[x] = chip8->registers[y] >>= 0x1;
      chip8->registers[0xF] = lsb;
    } break;
    case 0x7: {
      uint8_t vx = chip8->registers[x];
      uint8_t vy = chip8->registers[y];
      chip8->registers[x] = vy - vx;
      chip8->registers[0xF] = (vy >= vx) ? 1 : 0;
    } break;
    case 0xE: {
      uint8_t msb = (chip8->registers[y] >> 0x7) & 0x01;
      chip8->registers[x] = chip8->registers[y] <<= 0x1;
      chip8->registers[0xF] = msb;
    } break;
    }
  } break;

  case 0x9:
    if (chip8->registers[x] != chip8->registers[y])
      chip8->program_counter += 2;
    break;

  case 0xA:
    chip8->index_register = nnn;
    break;

  case 0xB:
    chip8->program_counter = nnn + chip8->registers[0x0];
    break;

  case 0xC:
    chip8->registers[x] = (rand() % 256) & kk;
    break;

  case 0xD:
    chip8_draw_sprite(chip8, chip8->registers[x], chip8->registers[y], nibble);
    break;

  case 0xE:
    switch (kk) {
    case 0x9E:
      if (chip8->keypad[chip8->registers[x]])
        chip8->program_counter += 2;
      break;
    case 0xA1:
      if (!chip8->keypad[chip8->registers[x]])
        chip8->program_counter += 2;
      break;
    }
    break;

  case 0xF:
    switch (kk) {
    case 0x07:
      chip8->registers[x] = chip8->delay_timer;
      break;
    case 0x0A:
      chip8->waiting_for_key_register = true;
      chip8->key_register = x;
      break;
    case 0x15:
      chip8->delay_timer = chip8->registers[x];
      break;
    case 0x18:
      chip8->sound_timer = chip8->registers[x];
      break;

    case 0x1E:
      chip8->index_register += chip8->registers[x];
      break;

    case 0x29:
      chip8->index_register = FONTSET_START + (5 * chip8->registers[x]);
      break;

    case 0x33: {
      uint8_t vx = chip8->registers[x];

      chip8->memory[chip8->index_register + 2] = vx % 10;
      vx /= 10;

      chip8->memory[chip8->index_register + 1] = vx % 10;
      vx /= 10;

      chip8->memory[chip8->index_register] = vx % 10;
    } break;

    case 0x55:
      for (int i = 0; i <= x; i++) {
        chip8->memory[chip8->index_register + i] = chip8->registers[i];
      }
      chip8->index_register += x + 1;
      break;

    case 0x65:
      for (int i = 0; i <= x; i++) {
        chip8->registers[i] = chip8->memory[chip8->index_register + i];
      }
      chip8->index_register += x + 1;
      break;
    }
    break;
  }
}

uint8_t *chip8_get_display(t_chip8 chip8) { return chip8->display; }
uint8_t *chip8_get_keypad(t_chip8 chip8) { return chip8->keypad; }
uint8_t chip8_get_sound_timer(t_chip8 chip8) { return chip8->sound_timer; }
bool chip8_get_draw_flag(t_chip8 chip8) { return chip8->draw_flag; }
void chip8_set_draw_flag(t_chip8 chip8, bool flag) { chip8->draw_flag = flag; }
void chip8_key_pressed(t_chip8 chip8, uint8_t key) {
  if (chip8->waiting_for_key_register) {
    chip8->registers[chip8->key_register] = key;
    chip8->waiting_for_key_register = false;
  }
}
void chip8_set_sprite_drawn_this_frame(t_chip8 chip8, bool flag) {
  chip8->sprite_drawn_this_frame = flag;
}
