#ifndef DISASSEMBLER_H
#define DISASSEMBLER_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define DISASM_LINE_LEN 64

typedef struct rom *t_rom;

t_rom load_rom_in_memory(const char *rom_path);
void disassemble_rom(t_rom rom);
void free_rom_from_memory(t_rom rom);

size_t rom_get_size(t_rom rom);
size_t disassembler_line_count(t_rom rom);
void disassemble_line(t_rom rom, size_t index, char *out, size_t len);

bool disassembler_save(t_rom rom, const char *path);

#endif // DISASSEMBLER_H