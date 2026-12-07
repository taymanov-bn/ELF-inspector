#include "../include/elf-parser.h"
#include <stdio.h>



int hex_dump_elf32(struct Elf32Header* elf32) {
    if (!elf32) return -1;
    uint32_t counter = 0;
    uint32_t counter_ascii = 0;
    puts("=== HEX DUMP (52 bytes) ===");
    const unsigned char* ptr_elf = (const unsigned char *)elf32;
    const unsigned char* ptr_elf_ascii = (const unsigned char *)elf32;
    for (int i = 0; i < 4; i++) {
        printf("%08X: ", i*16);
        for (int j = 0; j < 16; j++) {
            if(counter >= 52) {
                while (counter != 89) {
                    printf(" ");
                    counter++;
                }
                break;
            }
            if (j == 8) printf(" ");
            printf("%02X ", *ptr_elf++);
            counter++;
        }
        printf(" |");
        for (int k = 0; k < 16; k++) {
            if (counter_ascii == 52) {
                break;
            }
            if (!isprint(*ptr_elf_ascii)) {
                putchar('.');
                ptr_elf_ascii++;
                counter_ascii++;
            } else {
                putchar(*ptr_elf_ascii);
                ptr_elf_ascii++;
                counter_ascii++;
            }
        }
        puts("|");
    } 
    puts("");
    return 0;
}

int hex_dump_elf64(struct Elf64Header* elf64) {
    if (!elf64) return -1;
    puts("=== HEX DUMP (64 bytes) ===");
    const unsigned char* ptr_elf = (const unsigned char *)elf64;
    const unsigned char* ptr_elf_ascii = (const unsigned char *)elf64;
    for (int i = 0; i < 4; i++) {
        printf("%08X: ", i*16);
        for (int j = 0; j < 16; j++) {
            if (j == 8) printf(" ");
            printf("%02X ", *ptr_elf++);
        }
        printf(" |");
        for (int k = 0; k < 16; k++) {
            if (!isprint(*ptr_elf_ascii)) {
                putchar('.');
                ptr_elf_ascii++;
            } else {
                putchar(*ptr_elf_ascii);
                ptr_elf_ascii++;
            }
        }
        puts("|");
    } 
    puts("");
    return 0;
}
