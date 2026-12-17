#pragma once
#include <stdint.h>
#include "../include/elf-parser.h"


struct Elf32SectionHeader* read_sections(const struct Elf32Header* elf32, const char* path);
struct Elf32SectionHeader* get_section_text(const struct Elf32Header* elf32, struct Elf32SectionHeader* elf32_sections, const char* path);

