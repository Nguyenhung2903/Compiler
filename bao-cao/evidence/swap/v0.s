.data
msg_div_zero: .asciz "Runtime error: Divide by zero!\n"
.text
.globl main
main:
    addi s0, sp, -4
    li s1, 0
L0:
    j L15
L1:
    j L2
L2:
    li t0, 7
    slli t0, t0, 2
    sub sp, sp, t0
L3:
    mv t0, s1
    addi t0, t0, 6
    addi sp, sp, -4
    sw t0, 0(sp)
L4:
    mv t0, s1
    li t1, 4
    add t0, t0, t1
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    addi sp, sp, -4
    sw t0, 0(sp)
L5:
    lw t0, 0(sp)
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    sw t0, 0(sp)
L6:
    lw t0, 0(sp)
    lw t1, 4(sp)
    slli t1, t1, 2
    sub t1, s0, t1
    sw t0, 0(t1)
    addi sp, sp, 8
L7:
    mv t0, s1
    li t1, 4
    add t0, t0, t1
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    addi sp, sp, -4
    sw t0, 0(sp)
L8:
    mv t0, s1
    li t1, 5
    add t0, t0, t1
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    addi sp, sp, -4
    sw t0, 0(sp)
L9:
    lw t0, 0(sp)
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    sw t0, 0(sp)
L10:
    lw t0, 0(sp)
    lw t1, 4(sp)
    slli t1, t1, 2
    sub t1, s0, t1
    sw t0, 0(t1)
    addi sp, sp, 8
L11:
    mv t0, s1
    li t1, 5
    add t0, t0, t1
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    addi sp, sp, -4
    sw t0, 0(sp)
L12:
    mv t0, s1
    li t1, 6
    add t0, t0, t1
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    addi sp, sp, -4
    sw t0, 0(sp)
L13:
    lw t0, 0(sp)
    lw t1, 4(sp)
    slli t1, t1, 2
    sub t1, s0, t1
    sw t0, 0(t1)
    addi sp, sp, 8
L14:
    slli t0, s1, 2
    sub t0, s0, t0
    lw t1, -8(t0)
    lw s1, -4(t0)
    addi sp, t0, 4
    jalr zero, 0(t1)
L15:
    li t0, 6
    slli t0, t0, 2
    sub sp, sp, t0
L16:
    mv t0, s1
    addi t0, t0, 4
    addi sp, sp, -4
    sw t0, 0(sp)
L17:
    li a7, 5
    ecall
    addi sp, sp, -4
    sw a0, 0(sp)
L18:
    lw t0, 0(sp)
    lw t1, 4(sp)
    slli t1, t1, 2
    sub t1, s0, t1
    sw t0, 0(t1)
    addi sp, sp, 8
L19:
    mv t0, s1
    addi t0, t0, 5
    addi sp, sp, -4
    sw t0, 0(sp)
L20:
    li a7, 5
    ecall
    addi sp, sp, -4
    sw a0, 0(sp)
L21:
    lw t0, 0(sp)
    lw t1, 4(sp)
    slli t1, t1, 2
    sub t1, s0, t1
    sw t0, 0(t1)
    addi sp, sp, 8
L22:
    li t0, 4
    slli t0, t0, 2
    sub sp, sp, t0
L23:
    mv t0, s1
    addi t0, t0, 4
    addi sp, sp, -4
    sw t0, 0(sp)
L24:
    mv t0, s1
    addi t0, t0, 5
    addi sp, sp, -4
    sw t0, 0(sp)
L25:
    li t0, 6
    slli t0, t0, 2
    add sp, sp, t0
L26:
    mv t0, s1
    sw s1, -8(sp)
    la t1, L27
    sw t1, -12(sp)
    sw t0, -16(sp)
    sub t2, s0, sp
    addi t2, t2, 4
    srli t2, t2, 2
    mv s1, t2
    j L1
L27:
    mv t0, s1
    li t1, 4
    add t0, t0, t1
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    addi sp, sp, -4
    sw t0, 0(sp)
L28:
    lw a0, 0(sp)
    li a7, 1
    ecall
    addi sp, sp, 4
L29:
    li a0, 10
    li a7, 11
    ecall
L30:
    mv t0, s1
    li t1, 5
    add t0, t0, t1
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    addi sp, sp, -4
    sw t0, 0(sp)
L31:
    lw a0, 0(sp)
    li a7, 1
    ecall
    addi sp, sp, 4
L32:
    li a0, 10
    li a7, 11
    ecall
L33:
    li a7, 10
    ecall

kpl_div_zero:
    la a0, msg_div_zero
    li a7, 4
    ecall
    li a7, 10
    ecall
