#include "../include/elf-parser.h"
#include "../include/disasm_rv32.h"
#include <stdlib.h>
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>


static const char* regs[32] = {
    "zero", "ra", "sp",  "gp",  "tp", "t0", "t1", "t2",
    "s0",   "s1", "a0",  "a1",  "a2", "a3", "a4", "a5",
    "a6",   "a7", "s2",  "s3",  "s4", "s5", "s6", "s7",
    "s8",   "s9", "s10", "s11", "t3", "t4", "t5", "t6"
};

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
        free(sections);
        close(fd);
        return NULL;
    }
    size_t total_size = elf32->e_shnum * sizeof(struct Elf32SectionHeader);
    ssize_t section_read_bytes = read(fd, sections, total_size);
    if (section_read_bytes < 0 || total_size != (size_t)section_read_bytes ) {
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
        if (elf32_sections[i].sh_name >= shstrtab_section->sh_size) continue;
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

struct SectionBuffer* read_section_text_instructions(const struct Elf32SectionHeader* section_text, const char* path) {
    if (!section_text || !path || section_text->sh_size == 0) return NULL;

    int fd = open(path, O_RDONLY);
    if (fd < 0) return NULL;


    if(lseek(fd, section_text->sh_offset, SEEK_SET) == -1) {
        close(fd);
        return NULL;
    }

    struct SectionBuffer* text_section = calloc(1, sizeof(struct SectionBuffer));
    if (!text_section) {
        close(fd);
        return NULL;
    }
    text_section->data = calloc(1, section_text->sh_size);
    if (!text_section->data) {
        free(text_section);
        close(fd);
        return NULL;
    }

    ssize_t read_bytes = read(fd, text_section->data, section_text->sh_size);
    if (read_bytes < 0) {
        free(text_section->data);
        free(text_section);
        close(fd);
        return NULL;
    }

    text_section->size = (size_t)read_bytes;
    text_section->vaddr = section_text->sh_addr;

    close(fd);
    return text_section;
}

int dis_asm_riscv32(struct SectionBuffer* section) {
    if (!section) return -1;

    if (section->size % 4 != 0) {
        puts("Not supported 2 byte instructions... \n");
        return 0;
    }

    for (uint64_t i = 0; i < section->size / 4; i++) {
        uint8_t opcode = section->data[i] & 0x7F;
        uint8_t rd = (section->data[i] >> 7) & 0x1F;
        uint8_t funct3 = (section->data[i] >> 12) & 0x7;
        uint8_t rs1 = (section->data[i] >> 15) & 0x1F;
        uint8_t rs2 = (section->data[i] >> 20) & 0x1F;
        uint8_t funct7 = (section->data[i] >> 25) & 0x7F;
        int32_t imm_12bit = (int32_t)(section->data[i] >> 20);
        int32_t imm = imm_12bit - (imm_12bit >> 11 == 1 ? 0x1000 : 0);
        int32_t imm_0x23_12bit = (int32_t)(((section->data[i] >> 25) << 5) | rd);
        int32_t imm_0x23 = imm_0x23_12bit - (imm_0x23_12bit >> 11 == 1 ? 0x1000 : 0);
        int32_t raw_b = (((section->data[i] >> 31) & 0x1)  << 12) |
                (((section->data[i] >> 7)  & 0x1)  << 11) |
                (((section->data[i] >> 25) & 0x3F) << 5)  |
                (((section->data[i] >> 8)  & 0xF)  << 1);
        int32_t imm_0x63 = (int32_t)((uint32_t)raw_b << 19) >> 19;
        int32_t imm_0x37 = (int32_t)(section->data[i] >> 12);
        int32_t raw_j = (((section->data[i] >> 31) & 0x1)   << 20) |
                (((section->data[i] >> 12) & 0xFF)  << 12) |
                (((section->data[i] >> 20) & 0x1)   << 11) |
                (((section->data[i] >> 21) & 0x3FF) << 1);
        int32_t imm_jal = raw_j - (raw_j >> 20 == 1 ? 0x200000 : 0);
        const char* mnemonica = "unknown";
        switch (opcode) {
            case 0x33:
                switch (funct3) {
                    case 0x0:
                        if (funct7 == 0x00) mnemonica = "add";
                        else if (funct7 == 0x20) mnemonica = "sub";
                        else if (funct7 == 0x01) mnemonica = "mul";
                        break;
                    case 0x1:
                        if (funct7 == 0x00) mnemonica = "sll";
                        else if (funct7 == 0x01) mnemonica = "mulh";
                        break;
                    case 0x2:
                        if (funct7 == 0x00) mnemonica = "slt";
                        else if (funct7 == 0x01) mnemonica = "mulhsu";
                        break;
                    case 0x3:
                        if (funct7 == 0x00) mnemonica = "sltu";
                        else if (funct7 == 0x01) mnemonica = "mulhu";
                        break;
                    case 0x4:
                        if (funct7 == 0x00) mnemonica = "xor";
                        else if (funct7 == 0x01) mnemonica = "div";
                        break;
                    case 0x5:
                        if (funct7 == 0x00) mnemonica = "srl";
                        else if (funct7 == 0x20) mnemonica = "sra";
                        else if (funct7 == 0x01) mnemonica = "divu";
                        break;
                    case 0x6:
                        if (funct7 == 0x00) mnemonica = "or";
                        else if (funct7 == 0x01) mnemonica = "rem";
                        break;
                    case 0x7:
                        if (funct7 == 0x00) mnemonica = "and";
                        else if (funct7 == 0x01) mnemonica = "remu";
                        break;
                }
                printf("%08X:   %08X    %s %s, %s, %s \n", 
                        section->vaddr,
                        section->data[i],
                        mnemonica,
                        regs[rd],
                        regs[rs1],
                        regs[rs2]
                       );
                break;
            case 0x13:
                switch(funct3) {
                    case 0x0: 
                        mnemonica = "addi";
                        break;
                    case 0x2: 
                        mnemonica = "slti";
                        break;
                    case 0x3: 
                        mnemonica = "sltiu";
                        break;
                    case 0x4:
                        mnemonica = "xori";
                        break;
                    case 0x6: 
                        mnemonica = "ori";
                        break;
                    case 0x7: 
                        mnemonica = "andi";
                        break;
                    case 0x1:
                        if (funct7 == 0x00) mnemonica = "slli";
                        imm = (int32_t)((section->data[i] >> 20) & 0x1F);
                        break;
                    case 0x05:
                        if (funct7 == 0x00) mnemonica = "srli";
                        else if (funct7 == 0x20) mnemonica = "srai";
                        imm = (int32_t)((section->data[i] >> 20) & 0x1F);
                        break;
                }
                printf("%08X:   %08X    %s %s, %s, %d\n",
                       section->vaddr,
                       section->data[i],
                       mnemonica,
                       regs[rd],
                       regs[rs1],
                       imm
                       );
                break;
            case 0x03:
                switch(funct3) {
                    case 0x0:
                        mnemonica = "lb";
                        break;
                    case 0x1:
                        mnemonica = "lh";
                        break;
                    case 0x2:
                        mnemonica = "lw";
                        break;
                    case 0x04:
                        mnemonica = "lbu";
                        break;
                    case 0x05:
                        mnemonica = "lhu";
                        break;
                    
                }
                printf("%08X:   %08X    %s %s, %d(%s)\n",
                       section->vaddr,
                       section->data[i],
                       mnemonica,
                       regs[rd],
                       imm,
                       regs[rs1]
                       );
                break;
            case 0x23:
                switch(funct3) {
                    case 0x0:
                        mnemonica = "sb";
                        break;
                    case 0x1:
                        mnemonica = "sh";
                        break;
                    case 0x2:
                        mnemonica = "sw";
                        break;
                }
                printf("%08X:   %08X    %s %s, %d(%s)\n",
                       section->vaddr,
                       section->data[i],
                       mnemonica,
                       regs[rs2],
                       imm_0x23,
                       regs[rs1]
                       );
                break;
            case 0x63:
                switch(funct3) {
                    case 0x0:
                        mnemonica = "beq";
                        break;
                    case 0x1:
                        mnemonica = "bne";
                        break;
                    case 0x4:
                        mnemonica = "blt";
                        break;
                    case 0x5:
                        mnemonica = "bge";
                        break;
                    case 0x6:
                        mnemonica = "bltu";
                        break;
                    case 0x7:
                        mnemonica = "bgeu";
                        break;
                }
                printf("%08X:   %08X    %s %s, %s, %08X\n",
                       section->vaddr,
                       section->data[i],
                       mnemonica,
                       regs[rs1],
                       regs[rs2],
                       (uint32_t)(section->vaddr + imm_0x63)

                       );
                break;
            case 0x37:
                mnemonica = "lui";
                printf("%08X:   %08X    %s %s, 0x%08X\n",
                       section->vaddr,
                       section->data[i], 
                       mnemonica, 
                       regs[rd],
                       imm_0x37
                       );
                break;
            case 0x17:
                mnemonica = "auipc";
                printf("%08X:   %08X    %s %s, 0x%08X\n",
                       section->vaddr,
                       section->data[i], 
                       mnemonica, 
                       regs[rd],
                       imm_0x37
                       );
                break;
            case 0x67:
                if (funct3 == 0x0) mnemonica = "jalr";
                printf("%08X:   %08X    %s %s, %d(%s)\n",
                       section->vaddr, 
                       section->data[i],
                       mnemonica,
                       regs[rd],
                       imm,
                       regs[rs1]
                       );
                break;
            case 0x6F: 
                mnemonica = "jal";
                printf("%08X:   %08X    %s %s, %08X\n",
                       section->vaddr,
                       section->data[i],
                       mnemonica,
                       regs[rd],
                       (uint32_t)(section->vaddr + imm_jal)
                       );
                break;
                
            case 0x73:
                if (section->data[i] == 0x00000073) mnemonica = "ecall";
                else if (section->data[i] == 0x00100073) mnemonica = "ebreak";
                printf("%08X:   %08X    %s\n",
                       section->vaddr,
                       section->data[i],
                       mnemonica
                       );
                break;
            default:
                printf("%08X:   %08X    .word 0x%08X\n",
                       section->vaddr,
                       section->data[i],
                       section->data[i]
                       );
                break;
        }
        section->vaddr += 4;   
    }

    return 0;

}
