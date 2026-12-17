#pragma once
#include <stdint.h>
#include "../include/elf-parser.h"

struct SectionBuffer {
    uint32_t* data;
    size_t size;
    uint32_t vaddr;
};

struct Elf32SectionHeader* read_sections(const struct Elf32Header* elf32, const char* path);
struct Elf32SectionHeader* get_section_text(const struct Elf32Header* elf32, struct Elf32SectionHeader* elf32_sections, const char* path);
struct SectionBuffer* read_section_text_instructions(const struct Elf32SectionHeader* section_text, const char* path);
int dis_asm_riscv32(struct SectionBuffer* section);
