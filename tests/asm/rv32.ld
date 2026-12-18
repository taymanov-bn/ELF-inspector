ENTRY(_start)
SECTIONS {
    . = 0x10000;
    .text : { *(.text) }
    /DISCARD/ : { *(.comment) *(.note*) *(.riscv.attributes) *(.eh_frame*) }
}
