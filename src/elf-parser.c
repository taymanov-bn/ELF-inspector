#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>
#include "../include/elf-parser.h"

void free_elf32(struct Elf32Header* elf32) {
    if (!elf32) return;
    free(elf32);
}

void free_elf64(struct Elf64Header* elf64) {
    if (!elf64) return;
    free(elf64);
}

int get_bitness(char* path) {
    if (!path) return -1;
    
    int fd = open(path, O_RDONLY);
    if (fd < 0) return -1;
    char ptr_elf[5];

    if (read(fd, &ptr_elf, 5) != 5) {
        close(fd);
        return -1;
    }
    close(fd);

    char bitness = ptr_elf[4];
    if (bitness == 1) {
        return ELF_32B;
    } else if (bitness == 2) return ELF_64B;

    return -1;
}

struct Elf32Header* read_elf32(const char* path) {
    if (!path) return NULL;

    int fd = open(path, O_RDONLY);
    if (fd < 0) return NULL;
    
    struct Elf32Header* elf32 = calloc(1, sizeof(struct Elf32Header));
    if (!elf32) {
        fprintf(stderr, "Failed to allocate memory for elf32");
        close(fd);
        return NULL;
    }
    if ((read(fd, elf32, sizeof(*elf32))) != sizeof(*elf32)) {
        free_elf32(elf32);
        close(fd);
        return NULL;
    }

    close(fd);
    return elf32;
}

struct Elf64Header* read_elf64(const char* path) {
    if (!path) return NULL;

    int fd = open(path, O_RDONLY);
    if (fd < 0) return NULL;
    
    struct Elf64Header* elf64 = calloc(1, sizeof(struct Elf64Header));
    if (!elf64) {
        fprintf(stderr, "Failed to allocate memory for elf64");
        close(fd);
        return NULL;
    }
    if (read(fd, elf64, sizeof(*elf64)) != sizeof(*elf64)) {
        free_elf64(elf64);
        close(fd);
        return NULL;
    }
    close(fd);
    return elf64;
}

int elf64_header(struct Elf64Header* elf64) {
    if (!elf64) return -1;
    puts("=== ELF HEADER ===");
    printf("Class:                  ELF%d (%d-bit)\n", ELF_BITNESS(elf64->EI_CLASS), ELF_BITNESS(elf64->EI_CLASS));
    printf("Data encoding:          %s\n", ELF_ENDIAN(elf64->EI_DATA));
    printf("Type:                   %s\n", ELF_TYPE(elf64->e_type));
    printf("Machine:                %s\n", ELF_MACHINE(elf64->e_machine));
    printf("Entry point address:    0x%llX\n", (unsigned long long)elf64->e_entry);
    printf("Program headers offset: %lu bytes (%d entries)\n", elf64->e_phoff, elf64->e_phnum);
    printf("Section headers offset: %lu bytes (%d entries)\n", elf64->e_shoff, elf64->e_shnum);
    puts("");
    return 0;
}

int elf32_header(struct Elf32Header* elf32) {
    if (!elf32) return -1;
    puts("=== ELF HEADER ===");
    printf("Class:                  ELF%d (%d-bit)\n", ELF_BITNESS(elf32->EI_CLASS), ELF_BITNESS(elf32->EI_CLASS));
    printf("Data encoding:          %s\n", ELF_ENDIAN(elf32->EI_DATA));
    printf("Type:                   %s\n", ELF_TYPE(elf32->e_type));
    printf("Machine:                %s\n", ELF_MACHINE(elf32->e_machine));
    printf("Entry point address:    0x%X\n", (unsigned int)elf32->e_entry);
    printf("Program headers offset: %u bytes (%d entries)\n", elf32->e_phoff, elf32->e_phnum);
    printf("Section headers offset: %u bytes (%d entries)\n", elf32->e_shoff, elf32->e_shnum);
    puts("");
    return 0;
}



