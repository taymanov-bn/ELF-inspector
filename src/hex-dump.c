#include "../include/elf-parser.h"
#include <stdio.h>
#include <ctype.h>


int print_hex_dump(const union ElfHeader* elf, unsigned int dump_size) {
    puts("");
    if (!elf) return -1;
    printf("=== HEX DUMP (%d bytes) ===\n", dump_size);
    unsigned int counter = 0;
    unsigned int counter_ascii = 0;
    unsigned char* ptr_raw_byte = (unsigned char *)elf->raw_byte;
    unsigned char* ptr_raw_byte_ascii = (unsigned char *)elf->raw_byte;

    for (int i = 1; i <= 4; i++) {
        printf("%.08x: ", (i - 1) * 16);
        for (int j = 0; j < 16; j++) {
            if (j == 8) printf(" ");
            if (counter < dump_size) {
                printf("%.02X ", *ptr_raw_byte++);
                counter++;
            } else printf("   ");
        }
        printf(" |");
        for (int k = 0; k < 16; k++) {
            if (counter_ascii >= dump_size) {
                break;
            }
            if (!isprint(*ptr_raw_byte_ascii)) {
                putchar('.');
                ptr_raw_byte_ascii++;
                counter_ascii++;
                continue;
            }
            putchar(*ptr_raw_byte_ascii++);
            counter_ascii++;
        }
        puts("|");
    }
    puts("");
    return 0;
}
