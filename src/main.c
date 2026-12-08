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
    union ElfHeader elf = {0};
    read_elf_header(&elf, path);
    int dump_size = get_header_size(&elf);
    if (dump_size < 0) return -1;
    print_hex_dump(&elf, dump_size);
    print_elf_header(&elf, dump_size);
    return 0;
}
