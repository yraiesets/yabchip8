#include "../includes/disassembler.h"

#define PROGRAM_SPACE 0x200

struct rom {
    uint8_t* content;
    size_t size;
};

void decode_op(uint8_t* content, int program_counter) {

    printf("%04X\t %02X%02X\t", program_counter, content[program_counter], content[program_counter + 1]);

    uint8_t first_nibble = content[program_counter] >> 0x4; //First nible of first byte
    uint8_t second_byte = content[program_counter + 1];

    switch (first_nibble) {
        case 0x0:
            switch (second_byte) {
                case 0xE0: puts("CLS"); break;
                case 0xEE: puts("RET"); break;
                default:
            }
        break;
        default: puts("Not yet implemented");
    }


}

t_rom load_rom_in_memory(const char* rom_path) {

    t_rom rom = (t_rom) malloc(sizeof(struct rom));

    if (rom == NULL) {
        fprintf(stderr, "Error while allocating memory. Try again.\n");
        exit(EXIT_FAILURE);
    }

    FILE* fp = NULL;

    fp = fopen(rom_path, "rb");

    if (fp == NULL) {
        fprintf(stderr, "Error while loading rom %s. Try again.\n", rom_path);
        exit(EXIT_FAILURE);
    }

    fseek(fp, 0, SEEK_END);
    rom->size = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    rom->content = (uint8_t*) malloc((rom->size + PROGRAM_SPACE) * sizeof(uint8_t));

    if (rom->content == NULL) {
        fprintf(stderr, "Error while allocating rom memory. Try again.\n");
        exit(EXIT_FAILURE);
    }

    const size_t bytes_read = fread(rom->content + PROGRAM_SPACE, sizeof(uint8_t), rom->size, fp);

    if (bytes_read != rom->size) {
        fprintf(stderr, "Error while parsing rom %s. Try again\n", rom_path);
        exit(EXIT_FAILURE);
    }

    fclose(fp);

    return rom;
}

void disassemble_rom(t_rom rom) {

    printf("Address\tOpcode\tNotes\n");

    for (int program_counter = PROGRAM_SPACE; program_counter < rom->size + PROGRAM_SPACE; program_counter += 2) {
        decode_op(rom->content, program_counter);
    }

}


void free_rom_from_memory(t_rom rom) {
    free(rom->content);
    free(rom);
}
