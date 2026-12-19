    .section .text
    .globl _start
_start:
    addi a0, zero, 5
    addi a1, zero, 3
    add  t0, a0, a1
    sub  t1, a0, a1
    and  t2, a0, a1
    or   t3, a0, a1
    xor  t4, a0, a1
    sll  t5, a0, a1
    srl  t6, a0, a1
    sra  s0, a0, a1
    slt  s1, a0, a1
    sltu s2, a0, a1
    addi a0, a0, -1
    andi a1, a0, -16
    ori  a2, a1, -8
    xori a3, a2, -1
    slli t0, a0, 3
    srli t1, a0, 5
    srai t2, a0, 7
    addi a4, zero, 64
    sw   a0, -4(a4)
    lw   a5, -8(a4)
    sh   a1, -2(a4)
    lh   a6, -12(a4)
    sb   a0, -1(a4)
    lb   a7, -3(a4)
    beq  a0, a1, forward
    bne  a0, a1, forward
    blt  a1, a0, forward
    bge  a0, a1, forward
    bltu a1, a0, forward
    bgeu a0, a1, forward
forward:
    lui   a0, 0x12345
    auipc a1, 1
    jal   ra, func
    jal   zero, end
func:
    jalr  zero, ra, 0
loop:
    addi  t3, t3, -1
    bne   t3, zero, loop
    jal   ra, forward
    fence
    fence rw, rw
    fence.i
    ecall
    ebreak
end:
    jal   zero, end
