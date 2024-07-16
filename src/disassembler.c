#include "../includes/disassembler.h"

#define PROGRAM_SPACE 0x200

struct rom {
    uint8_t* content;
    size_t size;
};

void decode_op(uint8_t* content, int program_counter) {

    printf("%04X\t %02X%02X\t", program_counter, content[program_counter], content[program_counter + 1]);

    uint8_t first_nibble = content[program_counter] >> 0x4; //First nibble of first byte
    uint8_t second_nibble = content[program_counter] & 0x0F; //Second nibble of first byte
    uint8_t second_byte = content[program_counter + 1];

    switch (first_nibble) {

        case 0x0:

            switch (second_byte) {
                case 0xE0: puts("CLS"); break;
                case 0xEE: puts("RET"); break;
                default: puts("Unknown 0 Opcode"); break;
            }

        break;

        case 0x1: printf("JP %03X\n", (second_nibble << 0x8) | second_byte); break;
        case 0x2: printf("CALL %03X\n", (second_nibble << 0x8) | second_byte); break;
        case 0x3: printf("SE V%X, %02X\n", second_nibble, second_byte); break;
        case 0x4: printf("SNE V%X, %02X\n", second_nibble, second_byte); break;
        case 0x5: printf("SE V%X, V%X\n", second_nibble, (second_byte & 0xF0) >> 0x4); break;
        case 0x6: printf("LD V%X, %02X\n", second_nibble, second_byte); break;
        case 0x7: printf("ADD V%X, %02X\n", second_nibble, second_byte); break;

        case 0x8:

            switch (second_byte & 0x0F) {
                case 0x0: printf("LD V%X, V%X\n", second_nibble, (second_byte & 0xF0) >> 0x4); break;
                case 0x1: printf("OR V%X, V%X\n", second_nibble, (second_byte & 0xF0) >> 0x4); break;
                case 0x2: printf("AND V%X, V%X\n", second_nibble, (second_byte & 0xF0) >> 0x4); break;
                case 0x3: printf("XOR V%X, V%X\n", second_nibble, (second_byte & 0xF0) >> 0x4); break;
                case 0x4: printf("ADD V%X, V%X\n", second_nibble, (second_byte & 0xF0) >> 0x4); break;
                case 0x5: printf("SUB V%X, V%X\n", second_nibble, (second_byte & 0xF0) >> 0x4); break;
                case 0x6: printf("SHR V%X\n", second_nibble); break;
                case 0x7: printf("SUBN V%X, V%X\n", second_nibble, (second_byte & 0xF0) >> 0x4); break;
                case 0xE: printf("SHL V%X\n", second_nibble); break;
                default: puts("Unknown 8 Opcode"); break;
            }

        break;

        case 0x9: printf("SNE V%X, V%X\n", second_nibble, (second_byte & 0xF0) >> 0x4); break;
        case 0xA: printf("LD I, %03X\n", (second_nibble << 0x8) | second_byte); break;
        case 0xB: printf("JP V0, %03X\n", (second_nibble << 0x8) | second_byte); break;
        case 0xC: printf("RND V%X, %03X\n", second_nibble, (second_nibble << 0x8) | second_byte); break;

        case 0xD:
            const uint8_t first_nibble_second_byte = content[program_counter + 1] >> 0x4;
            const uint8_t second_nibble_second_bye = content[program_counter + 1] & 0x0F;
            printf("DRW V%X, V%X, %X\n", second_nibble, first_nibble_second_byte, second_nibble_second_bye);
            break;

        case 0xE:

            switch (second_byte) {
                case 0x9E: printf("SKP V%X\n", second_nibble); break;
                case 0xA1 : printf("SKNP V%X\n", second_nibble); break;
                default: puts("Unknown E Opcode");
            }

        break;

        case 0xF:

            switch (second_byte) {
                case 0x07: printf("LD V%X, DT\n", second_nibble); break;
                case 0x0A: printf("LD V%X, K\n", second_nibble); break;
                case 0x15: printf("LD DT, V%X\n", second_nibble); break;
                case 0x18: printf("LD ST, V%X\n", second_nibble); break;
                case 0x1E: printf("ADD I, V%X\n", second_nibble); break;
                case 0x29: printf("LD F, V%X\n", second_nibble); break;
                case 0x33: printf("LD B, V%X\n", second_nibble); break;
                case 0x55: printf("LD [I], V%X\n", second_nibble); break;
                case 0x65: printf("LD V%X, [I]\n", second_nibble); break;
                default: puts("Unknown F Opcode");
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
