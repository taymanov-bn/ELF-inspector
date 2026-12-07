#include <stdio.h>
#include <stdint.h>
#include <fcntl.h>
#include <unistd.h>
#include "../include/hex-dump.h"

int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Invalid number of arguments!");
        return -1;
    }
    char* path = argv[1];
    int bitness = get_bitness(path);
    if (bitness == 64) {
        struct Elf64Header* elf64 = read_elf64(path);
        if (!elf64) puts("Error to read elf64");
        hex_dump_elf64(elf64);
        elf64_header(elf64);
        free_elf64(elf64);
    } else if (bitness == 32) {
        struct Elf32Header* elf32 = read_elf32(path);
        if (!elf32) puts("Error to read elf32");
        hex_dump_elf32(elf32);
        elf32_header(elf32);
        free_elf32(elf32);
    }
    return 0;
}
