#include <stdio.h>
#include <stdint.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <ctype.h>

#define ELF_32B 32
#define ELF_64B 64

#define ELF_BITNESS(byte) ((byte) == 1 ? 32 : ((byte) == 2 ? 64 : 0))
#define ELF_ENDIAN(byte) ((byte) == 1 ? "Little-endian" : ((byte) == 2 ? "Big-endian" : "Unknown"))
#define ELF_TYPE(byte) (                                                \
                         (byte) == 0 ? "No file type (ET_NONE)":        \
                         (byte) == 1 ? "Relocatable file (ET_REL)":     \
                         (byte) == 2 ? "Executable file (ET_EXEC)":     \
                         (byte) == 3 ? "Shared object file (ET_DYN)":   \
                         (byte) == 4 ? "Core file (ET_CORE)" : "Unknown"\
                        )
#define ELF_MACHINE(value) (                                    \
                            (value) == 0x03 ? "x86 (0x03)":     \
                            (value) == 0x28 ? "ARM (0x28)":     \
                            (value) == 0x3E ? "x86-64 (0x3E)":  \
                            (value) == 0xB7 ? "AArch64 (0xB7)": \
                            (value) == 0xF3 ? "RISC-V (0xF3)":  \
                            "Unknown"                          \
)

struct Elf32Header {
    uint8_t e_ident[4];
    uint8_t EI_CLASS;
    uint8_t EI_DATA;
    uint8_t EI_VERSION;
    uint8_t EI_PAD[9];
    uint16_t e_type;
    uint16_t e_machine;
    uint32_t e_version;
    uint32_t e_entry;
    uint32_t e_phoff;
    uint32_t e_shoff;
    uint32_t e_flags;
    uint16_t e_ehsize;
    uint16_t e_phentsize; // Размер одной записи в таблице программных заголовков
    uint16_t e_phnum;     // Количество записей в таблице программных заголовков
    uint16_t e_shentsize; // Размер одной записи в таблице секций
    uint16_t e_shnum;     // Количество записей в таблице секций
    uint16_t e_shstrndx;  // Индекс секции с именами всех остальных секций
}__attribute__((packed));

struct Elf64Header {
    uint8_t e_ident[4];
    uint8_t EI_CLASS;
    uint8_t EI_DATA;
    uint8_t EI_VERSION;
    uint8_t EI_PAD[9];
    uint16_t e_type;
    uint16_t e_machine;
    uint32_t e_version;
    uint64_t e_entry;
    uint64_t e_phoff;
    uint64_t e_shoff;
    uint32_t e_flags;
    uint16_t e_ehsize;
    uint16_t e_phentsize; // Размер одной записи в таблице программных заголовков
    uint16_t e_phnum;     // Количество записей в таблице программных заголовков
    uint16_t e_shentsize; // Размер одной записи в таблице секций
    uint16_t e_shnum;     // Количество записей в таблице секций
    uint16_t e_shstrndx;  // Индекс секции с именами всех остальных секций
}__attribute__((packed));


/* 
0x03 (3) = x86, 
0x28 (40) = ARM, 
0x3E (62) = x86-64, 
0xB7 (183) = AArch64, 
0xF3 (243) = RISC-V 
*/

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


int hex_dump_elf32(struct Elf32Header* elf32) {
    if (!elf32) return -1;
    uint32_t counter = 0;
    uint32_t counter_ascii = 0;
    puts("=== HEX DUMP (52 bytes) ===");
    const unsigned char* ptr_elf = (const unsigned char *)elf32;
    const unsigned char* ptr_elf_ascii = (const unsigned char *)elf32;
    for (int i = 0; i < 4; i++) {
        printf("%08X: ", i*16);
        for (int j = 0; j < 16; j++) {
            if(counter >= 52) {
                while (counter != 89) {
                    printf(" ");
                    counter++;
                }
                break;
            }
            if (j == 8) printf(" ");
            printf("%02X ", *ptr_elf++);
            counter++;
        }
        printf(" |");
        for (int k = 0; k < 16; k++) {
            if (counter_ascii == 52) {
                break;
            }
            if (!isprint(*ptr_elf_ascii)) {
                putchar('.');
                ptr_elf_ascii++;
                counter_ascii++;
            } else {
                putchar(*ptr_elf_ascii);
                ptr_elf_ascii++;
                counter_ascii++;
            }
        }
        puts("|");
    } 
    puts("");
    return 0;
}

int hex_dump_elf64(struct Elf64Header* elf64) {
    if (!elf64) return -1;
    puts("=== HEX DUMP (64 bytes) ===");
    const unsigned char* ptr_elf = (const unsigned char *)elf64;
    const unsigned char* ptr_elf_ascii = (const unsigned char *)elf64;
    for (int i = 0; i < 4; i++) {
        printf("%08X: ", i*16);
        for (int j = 0; j < 16; j++) {
            if (j == 8) printf(" ");
            printf("%02X ", *ptr_elf++);
        }
        printf(" |");
        for (int k = 0; k < 16; k++) {
            if (!isprint(*ptr_elf_ascii)) {
                putchar('.');
                ptr_elf_ascii++;
            } else {
                putchar(*ptr_elf_ascii);
                ptr_elf_ascii++;
            }
        }
        puts("|");
    } 
    puts("");
    return 0;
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



int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Invalid number of arguments!");
        return -1;
    }
    char* path = argv[1];
    int bitness = get_bitness(path);
    if (bitness == 64) {
        struct Elf64Header* elf64 = read_elf64(path);
        if (!elf64) puts("Error to read elf64");
        hex_dump_elf64(elf64);
        elf64_header(elf64);
        free_elf64(elf64);
    } else if (bitness == 32) {
        struct Elf32Header* elf32 = read_elf32(path);
        if (!elf32) puts("Error to read elf32");
        hex_dump_elf32(elf32);
        elf32_header(elf32);
        free_elf32(elf32);
    }
    return 0;
}
