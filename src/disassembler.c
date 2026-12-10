#include "../includes/disassembler.h"
#include <stdio.h>
#include <stdlib.h>

#define PROGRAM_SPACE 0x200

struct rom
{
  uint8_t *content;
  size_t size;
};

static void decode_op(uint8_t first_byte, uint8_t second_byte, char *out,
                      size_t len)
{

  uint8_t first_nibble = first_byte >> 0x4;
  uint8_t second_nibble = first_byte & 0x0F;
  uint8_t third_nibble = (second_byte & 0xF0) >> 0x4;
  uint8_t fourth_nibble = second_byte & 0x0F;
  uint16_t address = (second_nibble << 0x8) | second_byte;

  switch (first_nibble)
  {

  case 0x0:
    switch (second_byte)
    {
    case 0xE0:
      snprintf(out, len, "CLS");
      break;
    case 0xEE:
      snprintf(out, len, "RET");
      break;
    default:
      snprintf(out, len, "Unknown 0 Opcode");
      break;
    }
    break;

  case 0x1:
    snprintf(out, len, "JP %03X", address);
    break;
  case 0x2:
    snprintf(out, len, "CALL %03X", address);
    break;
  case 0x3:
    snprintf(out, len, "SE V%X, %02X", second_nibble, second_byte);
    break;
  case 0x4:
    snprintf(out, len, "SNE V%X, %02X", second_nibble, second_byte);
    break;
  case 0x5:
    snprintf(out, len, "SE V%X, V%X", second_nibble, third_nibble);
    break;
  case 0x6:
    snprintf(out, len, "LD V%X, %02X", second_nibble, second_byte);
    break;
  case 0x7:
    snprintf(out, len, "ADD V%X, %02X", second_nibble, second_byte);
    break;

  case 0x8:
    switch (fourth_nibble)
    {
    case 0x0:
      snprintf(out, len, "LD V%X, V%X", second_nibble, third_nibble);
      break;
    case 0x1:
      snprintf(out, len, "OR V%X, V%X", second_nibble, third_nibble);
      break;
    case 0x2:
      snprintf(out, len, "AND V%X, V%X", second_nibble, third_nibble);
      break;
    case 0x3:
      snprintf(out, len, "XOR V%X, V%X", second_nibble, third_nibble);
      break;
    case 0x4:
      snprintf(out, len, "ADD V%X, V%X", second_nibble, third_nibble);
      break;
    case 0x5:
      snprintf(out, len, "SUB V%X, V%X", second_nibble, third_nibble);
      break;
    case 0x6:
      snprintf(out, len, "SHR V%X", second_nibble);
      break;
    case 0x7:
      snprintf(out, len, "SUBN V%X, V%X", second_nibble, third_nibble);
      break;
    case 0xE:
      snprintf(out, len, "SHL V%X", second_nibble);
      break;
    default:
      snprintf(out, len, "Unknown 8 Opcode");
      break;
    }
    break;

  case 0x9:
    snprintf(out, len, "SNE V%X, V%X", second_nibble, third_nibble);
    break;
  case 0xA:
    snprintf(out, len, "LD I, %03X", address);
    break;
  case 0xB:
    snprintf(out, len, "JP V0, %03X", address);
    break;
  case 0xC:
    snprintf(out, len, "RND V%X, %02X", second_nibble, second_byte);
    break;
  case 0xD:
    snprintf(out, len, "DRW V%X, V%X, %X", second_nibble, third_nibble,
             fourth_nibble);
    break;

  case 0xE:
    switch (second_byte)
    {
    case 0x9E:
      snprintf(out, len, "SKP V%X", second_nibble);
      break;
    case 0xA1:
      snprintf(out, len, "SKNP V%X", second_nibble);
      break;
    default:
      snprintf(out, len, "Unknown E Opcode");
      break;
    }
    break;

  case 0xF:
    switch (second_byte)
    {
    case 0x07:
      snprintf(out, len, "LD V%X, DT", second_nibble);
      break;
    case 0x0A:
      snprintf(out, len, "LD V%X, K", second_nibble);
      break;
    case 0x15:
      snprintf(out, len, "LD DT, V%X", second_nibble);
      break;
    case 0x18:
      snprintf(out, len, "LD ST, V%X", second_nibble);
      break;
    case 0x1E:
      snprintf(out, len, "ADD I, V%X", second_nibble);
      break;
    case 0x29:
      snprintf(out, len, "LD F, V%X", second_nibble);
      break;
    case 0x33:
      snprintf(out, len, "LD B, V%X", second_nibble);
      break;
    case 0x55:
      snprintf(out, len, "LD [I], V%X", second_nibble);
      break;
    case 0x65:
      snprintf(out, len, "LD V%X, [I]", second_nibble);
      break;
    default:
      snprintf(out, len, "Unknown F Opcode");
      break;
    }
    break;

  default:
    snprintf(out, len, "Not yet implemented");
    break;
  }
}

t_rom load_rom_in_memory(const char *rom_path)
{

  FILE *fp = fopen(rom_path, "rb");

  if (fp == NULL)
  {
    fprintf(stderr, "Error while loading rom %s. Try again.\n", rom_path);
    return NULL;
  }

  fseek(fp, 0, SEEK_END);
  long size = ftell(fp);
  fseek(fp, 0, SEEK_SET);

  if (size <= 0)
  {
    fprintf(stderr, "Error while parsing rom %s. Try again\n", rom_path);
    fclose(fp);
    return NULL;
  }

  t_rom rom = (t_rom)malloc(sizeof(struct rom));

  if (rom == NULL)
  {
    fprintf(stderr, "Error while allocating memory. Try again.\n");
    fclose(fp);
    return NULL;
  }

  rom->size = (size_t)size;
  rom->content =
      (uint8_t *)malloc((rom->size + PROGRAM_SPACE) * sizeof(uint8_t));

  if (rom->content == NULL)
  {
    fprintf(stderr, "Error while allocating rom memory. Try again.\n");
    free(rom);
    fclose(fp);
    return NULL;
  }

  const size_t bytes_read =
      fread(rom->content + PROGRAM_SPACE, sizeof(uint8_t), rom->size, fp);

  fclose(fp);

  if (bytes_read != rom->size)
  {
    fprintf(stderr, "Error while parsing rom %s. Try again\n", rom_path);
    free_rom_from_memory(rom);
    return NULL;
  }

  return rom;
}

size_t rom_get_size(t_rom rom) { return rom->size; }

size_t disassembler_line_count(t_rom rom) { return (rom->size + 1) / 2; }

void disassemble_line(t_rom rom, size_t index, char *out, size_t len)
{

  size_t offset = index * 2;
  size_t address = PROGRAM_SPACE + offset;
  uint8_t first_byte = rom->content[address];

  if (offset + 1 >= rom->size)
  {
    snprintf(out, len, "%04zX  %02X    (single byte)", address, first_byte);
    return;
  }

  uint8_t second_byte = rom->content[address + 1];
  char instruction[32];

  decode_op(first_byte, second_byte, instruction, sizeof(instruction));
  snprintf(out, len, "%04zX  %02X%02X  %s", address, first_byte, second_byte,
           instruction);
}

bool disassembler_save(t_rom rom, const char *path)
{

  FILE *fp = fopen(path, "w");

  if (fp == NULL)
  {
    fprintf(stderr, "Error while creating %s.\n", path);
    return false;
  }

  char line[DISASM_LINE_LEN];

  fprintf(fp, "Address\tOpcode\tNotes\n");

  for (size_t i = 0; i < disassembler_line_count(rom); i++)
  {
    disassemble_line(rom, i, line, sizeof(line));
    fprintf(fp, "%s\n", line);
  }

  return fclose(fp) == 0;
}

void disassemble_rom(t_rom rom)
{

  char line[DISASM_LINE_LEN];

  printf("Address\tOpcode\tNotes\n");

  for (size_t i = 0; i < disassembler_line_count(rom); i++)
  {
    disassemble_line(rom, i, line, sizeof(line));
    printf("%s\n", line);
  }
}

void free_rom_from_memory(t_rom rom)
{
  if (rom != NULL)
  {
    free(rom->content);
    free(rom);
  }
}