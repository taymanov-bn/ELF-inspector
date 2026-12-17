#include "../include/elf-parser.h"
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

struct Elf32SectionHeader* read_sections(const struct Elf32Header* elf32, const char* path) {
    if (!elf32 || !path || elf32->e_shnum == 0) return NULL;

    struct Elf32SectionHeader* sections = calloc(elf32->e_shnum, sizeof(struct Elf32SectionHeader));
    if (!sections) return NULL;

    int fd = open(path, O_RDONLY);
    if (fd < 0) {
        free(sections);
        return NULL;
    }

    if (lseek(fd, elf32->e_shoff, SEEK_SET) == -1) {
        close(fd);
        return NULL;
    }
    size_t total_size = elf32->e_shnum * sizeof(struct Elf32SectionHeader);
    ssize_t section_read_bytes = read(fd, sections, total_size);
    if ((size_t)section_read_bytes < 0 || total_size != section_read_bytes ) {
        close(fd);
        free(sections);
        return NULL;
    }
    close(fd);
    return sections;

}


struct Elf32SectionHeader* get_section_text(const struct Elf32Header* elf32, struct Elf32SectionHeader* elf32_sections, const char* path) {
    if (!elf32 || !elf32_sections || !path) return NULL;
    if (elf32->e_shstrndx >= elf32->e_shnum) return NULL;
    const struct Elf32SectionHeader* shstrtab_section = &elf32_sections[elf32->e_shstrndx];
    int fd = open(path, O_RDONLY);
    if (fd < 0) {
        return NULL;
    }

    if (lseek(fd, shstrtab_section->sh_offset, SEEK_SET) == -1) {
        close(fd);
        return NULL;
    }

    char* buffer = calloc(1, shstrtab_section->sh_size + 1);
    if (!buffer) {
        close(fd);
        return NULL;
    }

    ssize_t read_bytes = read(fd, buffer, shstrtab_section->sh_size);
    if ((size_t)read_bytes != shstrtab_section->sh_size || read_bytes < 0) {
        close(fd);
        free(buffer);
        return NULL;
    }

    for (uint16_t i = 0; i < elf32->e_shnum; i++) {
        if (strcmp(&buffer[elf32_sections[i].sh_name], ".text") == 0) {
            close(fd);
            free(buffer);
            return (elf32_sections + i);
        }            
    }

    close(fd);
    free(buffer);
    return NULL;


}

uint8_t* read_section_text_instructions(const struct Elf32SectionHeader* section_text, const char* path) {
    if (!section_text || !path || section_text->sh_size == 0) return NULL;

    int fd = open(path, O_RDONLY);
    if (fd < 0) return NULL;


    if(lseek(fd, section_text->sh_offset, SEEK_SET) == -1) {
        close(fd);
        return NULL;
    }

    uint8_t* buffer = calloc(1, section_text->sh_size + 1);
    if (!buffer) {
        close(fd);
        return NULL;
    }

    ssize_t read_bytes = read(fd, buffer, section_text->sh_size);
    if (read_bytes < 0 || (size_t)read_bytes != section_text->sh_size) {
        free(buffer);
        close(fd);
        return NULL;
    }

    close(fd);
    return buffer;
}
