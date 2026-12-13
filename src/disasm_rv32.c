#include "../include/elf-parser.h"
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

struct Elf32SectionHeader* read_sections(const struct Elf32Header* elf32, const char* path) {
    if (!elf32 || !path || elf32->e_shnum == 0) return NULL;

    struct Elf32SectionHeader* sections = calloc(elf32->e_shnum, sizeof(struct Elf32SectionHeader));
    if (!sections) return NULL;

    int fd = open(path, O_RDONLY);
    if (fd < 0) {
        free(sections);
        return NULL;
    }

    lseek(fd, elf32->e_shoff, SEEK_SET);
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


void* read_shstrtab(struct Elf32Header* elf32, struct Elf32SectionHeader* elf32_sections, const char* path) {
    if (!elf32 || !elf32_sections || !path) return NULL;
    if (elf32->e_shstrndx >= elf32->e_shnum) return NULL;
    const struct Elf32SectionHeader* shstrtab_section = &elf32_sections[elf32->e_shstrndx];
    int fd = open(path, O_RDONLY);
    if (fd < 0) {
        return NULL:
    }

    lseek(fd, shstrtab_section->sh_offset, SEEK_SET);

    char* buffer = calloc(1, shstrtab_section->sh_size + 1);
    if (!buffer) {
        close(fd);
        return NULL;
    }

    ssize_t read_bytes = read(fd, buffer, shstrtab_section->sh_size);
    if (read_bytes != shstrtab_section->sh_size) {
        close(fd);
        free(buffer);
        return NULL;
    }

    for (uint16_t i = 0; i < elf32->e_shnum; i++) {

    }



}
