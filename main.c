#include "includes/disassembler.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv) {

  if (argc < 3) {
    fprintf(stderr, "Usage :\n ./yabchip8 <flags> <arguments> <rom>\n");
    exit(EXIT_FAILURE);
  }

  if (!strcmp(argv[1], "-r")) {
    t_rom rom = load_rom_in_memory(argv[2]);
    disassemble_rom(rom);
    free_rom_from_memory(rom);
  }

  return EXIT_SUCCESS;
}
