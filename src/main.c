#include <stdio.h>
#include <stdlib.h>
#include "../include/disasm_rv32.h"
#include "../include/hex-dump.h"

static int is_elf_magic(const union ElfHeader* elf) {
    return elf->raw_byte[0] == 0x7F &&
           elf->raw_byte[1] == 'E' &&
           elf->raw_byte[2] == 'L' &&
           elf->raw_byte[3] == 'F';
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <elf-file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char* path = argv[1];
    union ElfHeader elf = {0};

    ssize_t bytes_read = read_elf_header(&elf, path);
    if (bytes_read < 0) return EXIT_FAILURE;

    if (bytes_read < 52 || !is_elf_magic(&elf)) {
        fprintf(stderr, "%s: not a valid ELF file\n", path);
        return EXIT_FAILURE;
    }

    int header_size = get_header_size(&elf);
    if (header_size < 0) {
        fprintf(stderr, "%s: unknown ELF class\n", path);
        return EXIT_FAILURE;
    }

    if (print_hex_dump(&elf, (unsigned int)header_size) != 0) return EXIT_FAILURE;
    if (print_elf_header(&elf, bytes_read) != 0) return EXIT_FAILURE;

    if (header_size == 52) {
        struct Elf32SectionHeader* sections = read_sections(&elf.elf32, path);
        if (!sections) {
            fprintf(stderr, "%s: failed to read section headers\n", path);
            return EXIT_FAILURE;
        }

        struct Elf32SectionHeader* text = get_section_text(&elf.elf32, sections, path);
        if (!text) {
            fprintf(stderr, "%s: .text section not found\n", path);
            free(sections);
            return EXIT_FAILURE;
        }

        struct SectionBuffer* sc_text = read_section_text_instructions(text, path);
        if (!sc_text) {
            fprintf(stderr, "%s: failed to read .text section\n", path);
            free(sections);
            return EXIT_FAILURE;
        }

        int status = dis_asm_riscv32(sc_text);
        free(sc_text->data);
        free(sc_text);
        free(sections);

        if (status != 0) return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
