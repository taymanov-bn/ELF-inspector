#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>
#include "../include/elf-parser.h"

int get_header_size(const union ElfHeader* elf) {
    if (!elf) return -1;

    if (elf->raw_byte[4] == 1) return 52;
    if (elf->raw_byte[4] == 2) return 64;
    return -1;
}


ssize_t read_elf_header(union ElfHeader* elf, const char* path) {
    if (!elf || !path) {
        return -1;
    }

    int fd = open(path, O_RDONLY);
    if (fd < 0) {
        perror("open");
        return -1;
    }

    ssize_t bytes_read = read(fd, elf, 64);
    if (bytes_read < 0) {
        perror("read");
        close(fd);
        return -1;
    }

    close(fd);
    return bytes_read;
}

static const char* get_elf_type(const uint16_t type) {
    switch (type) {
        case 0: return "No file type (ET_NONE)";
        case 1: return "Relocatable file (ET_REL)";
        case 2: return "Executable file (ET_EXEC)";
        case 3: return "Shared object file (ET_DYN)";
        case 4: return "Core file (ET_CORE)";
        default: return "Unknown";
    }
}

static const char* get_elf_machine(const uint16_t machine) {
    switch (machine) {
        case 0x03: return "x86 (0x03)";
        case 0x28: return "ARM (0x28)";
        case 0x3E: return "x86-64 (0x3E)";
        case 0xB7: return "AArch64 (0xB7)";
        case 0xF3: return "RISC-V (0xF3)";
        default: return "Unknown";
    }
} 

static void elf64_header(const struct Elf64Header* elf64) {
    puts("=== ELF HEADER ===");
    printf("Class:                  ELF%d (%d-bit)\n", ELF_BITNESS(elf64->EI_CLASS), ELF_BITNESS(elf64->EI_CLASS));
    printf("Data encoding:          %s\n", ELF_ENDIAN(elf64->EI_DATA));
    printf("Type:                   %s\n", get_elf_type(elf64->e_type));
    printf("Machine:                %s\n", get_elf_machine(elf64->e_machine));
    printf("Entry point address:    0x%llX\n", (unsigned long long)elf64->e_entry);
    printf("Program headers offset: %lu bytes (%d entries)\n", elf64->e_phoff, elf64->e_phnum);
    printf("Section headers offset: %lu bytes (%d entries)\n", elf64->e_shoff, elf64->e_shnum);
    puts("");
}

static void elf32_header(const struct Elf32Header* elf32) {
    puts("=== ELF HEADER ===");
    printf("Class:                  ELF%d (%d-bit)\n", ELF_BITNESS(elf32->EI_CLASS), ELF_BITNESS(elf32->EI_CLASS));
    printf("Data encoding:          %s\n", ELF_ENDIAN(elf32->EI_DATA));
    printf("Type:                   %s\n", get_elf_type(elf32->e_type));
    printf("Machine:                %s\n", get_elf_machine(elf32->e_machine));
    printf("Entry point address:    0x%X\n", (unsigned int)elf32->e_entry);
    printf("Program headers offset: %u bytes (%d entries)\n", elf32->e_phoff, elf32->e_phnum);
    printf("Section headers offset: %u bytes (%d entries)\n", elf32->e_shoff, elf32->e_shnum);
    puts("");
}



int print_elf_header(const union ElfHeader *elf, const ssize_t bytes_read) {
    if (!elf || bytes_read < 52) return -1;

    if (elf->raw_byte[0] != 0x7F || elf->raw_byte[1] != 'E' ||
        elf->raw_byte[2] != 'L'  || elf->raw_byte[3] != 'F') {
        puts("Not a valid binary file.");
        return 0;
    }

    if (elf->raw_byte[4] == 1) {
        elf32_header(&elf->elf32);
    } else if (elf->raw_byte[4] == 2) {
        elf64_header(&elf->elf64);
    } else {
        fprintf(stderr, "Unknown ELF class.\n");
        return -1;
    }
    return 0;
}
