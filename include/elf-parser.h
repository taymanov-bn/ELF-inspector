#pragma once
#include <stdint.h>
#include <ctype.h>
#include <unistd.h>

#define ELF_32B 32
#define ELF_64B 64

#define ELF_BITNESS(byte) ((byte) == 1 ? 32 : ((byte) == 2 ? 64 : 0))
#define ELF_ENDIAN(byte) ((byte) == 1 ? "Little-endian" : ((byte) == 2 ? "Big-endian" : "Unknown"))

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

union ElfHeader {
    char raw_byte[64];
    struct Elf32Header elf32;
    struct Elf64Header elf64;
};

struct Elf32SectionHeader {
    uint32_t sh_name;
    uint32_t sh_type;      //  Тип секции (1 = PROGBITS код/данные, 2 = SYMTAB таблица символов, 3 = STRTAB строки, 8 = NOBITS .bss)
    uint32_t sh_flags;     //  Флаги прав доступа (0x1 = запись W, 0x2 = выделяется в памяти A, 0x4 = исполняемый код X)
    uint32_t sh_addr;      //  Виртуальный адрес секции в памяти во время работы программы 
    uint32_t sh_offset;    //  Смещение в файле от самого начала ELF-файла, где лежат сырые байты этой секции
    uint32_t sh_size;      //  Размер секции в байтах внутри файла (для .bss — размер в памяти)
    uint32_t sh_link;      //  Ссылка на индекс другой связанной секции
    uint32_t sh_info;      //  Дополнительная служебная информация о секции
    uint32_t sh_addralign; //  Требуемое выравнивание секции в памяти (степень двойки)
    uint32_t sh_entsize;   //  Размер одной записи в байтах, если секция сама является таблицей (иначе 0)
} __attribute__((packed));




/* 
0x03 (3) = x86, 
0x28 (40) = ARM, 
0x3E (62) = x86-64, 
0xB7 (183) = AArch64, 
0xF3 (243) = RISC-V 
*/


int get_header_size(const union ElfHeader* elf);
ssize_t read_elf_header(union ElfHeader* elf, const char* path);
int print_elf_header(const union ElfHeader* elf, const ssize_t bytes_read);
