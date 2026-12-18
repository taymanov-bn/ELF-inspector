#include <stdio.h>
#include <stdint.h>
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>
#include "../include/disasm_rv32.h" 
#include "../include/hex-dump.h"

int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Invalid number of arguments!\n");
        return -1;
    }
    char* path = argv[1];
    union ElfHeader elf = {0};
    read_elf_header(&elf, path);
    int dump_size = get_header_size(&elf);
    if (dump_size < 0) return -1;
    print_hex_dump(&elf, dump_size);
    print_elf_header(&elf, dump_size);
    
    if (dump_size == 52) {
        struct Elf32Header* elf32 = &elf.elf32;
        struct Elf32SectionHeader* sections = read_sections(elf32, path);
        if (!sections) return -1;
        struct Elf32SectionHeader* text = get_section_text(elf32, sections, path);
        struct SectionBuffer* scText = read_section_text_instructions(text, path);
        if (!scText) return -1;
        dis_asm_riscv32(scText);
        free(sections);
        free(scText->data);
        free(scText);
    }

    return 0;
}
