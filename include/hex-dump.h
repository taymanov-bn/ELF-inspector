#pragma once
#include "../include/elf-parser.h"

int print_hex_dump(const union ElfHeader* elf, unsigned int dump_size);
