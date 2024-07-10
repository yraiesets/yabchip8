//
// Created by yraies on 09/07/24.
//

#ifndef DISASSEMBLER_H
#define DISASSEMBLER_H

#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>

typedef struct rom* t_rom;

t_rom load_rom_in_memory(const char* rom_path);
void disassemble_rom(t_rom rom);
void free_rom_from_memory(t_rom rom);

#endif //DISASSEMBLER_H
