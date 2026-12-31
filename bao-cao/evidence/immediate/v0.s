.data
msg_div_zero: .asciz "Runtime error: Divide by zero!\n"
.text
.globl main
main:
    addi s0, sp, -4
    li s1, 0
L0:
    j L1
L1:
    li t0, 6
    slli t0, t0, 2
    sub sp, sp, t0
L2:
    mv t0, s1
    addi t0, t0, 5
    addi sp, sp, -4
    sw t0, 0(sp)
L3:
    li a7, 5
    ecall
    addi sp, sp, -4
    sw a0, 0(sp)
L4:
    lw t0, 0(sp)
    lw t1, 4(sp)
    slli t1, t1, 2
    sub t1, s0, t1
    sw t0, 0(t1)
    addi sp, sp, 8
L5:
    mv t0, s1
    addi t0, t0, 4
    addi sp, sp, -4
    sw t0, 0(sp)
L6:
    mv t0, s1
    li t1, 5
    add t0, t0, t1
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    addi sp, sp, -4
    sw t0, 0(sp)
L7:
    li t0, 10
    addi sp, sp, -4
    sw t0, 0(sp)
L8:
    lw t1, 0(sp)
    lw t0, 4(sp)
    add t0, t0, t1
    addi sp, sp, 4
    sw t0, 0(sp)
L9:
    lw t0, 0(sp)
    lw t1, 4(sp)
    slli t1, t1, 2
    sub t1, s0, t1
    sw t0, 0(t1)
    addi sp, sp, 8
L10:
    mv t0, s1
    li t1, 4
    add t0, t0, t1
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    addi sp, sp, -4
    sw t0, 0(sp)
L11:
    lw a0, 0(sp)
    li a7, 1
    ecall
    addi sp, sp, 4
L12:
    li a0, 10
    li a7, 11
    ecall
L13:
    li a7, 10
    ecall

kpl_div_zero:
    la a0, msg_div_zero
    li a7, 4
    ecall
    li a7, 10
    ecall
