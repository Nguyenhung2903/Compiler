.data
msg_div_zero: .asciz "Runtime error: Divide by zero!\n"
.text
.globl main
main:
    addi s0, sp, -4
    li s1, 0
L0:
    j L22
L1:
    j L2
L2:
    li t0, 5
    slli t0, t0, 2
    sub sp, sp, t0
L3:
    mv t0, s1
    li t1, 4
    add t0, t0, t1
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    addi sp, sp, -4
    sw t0, 0(sp)
L4:
    li t0, 0
    addi sp, sp, -4
    sw t0, 0(sp)
L5:
    lw t0, 4(sp)
    lw t1, 0(sp)
    addi sp, sp, 4
    beq t0, t1, EQ_TRUE_5
    li t0, 0
    j EQ_END_5
EQ_TRUE_5:
    li t0, 1
EQ_END_5:
    sw t0, 0(sp)
L6:
    lw t0, 0(sp)
    addi sp, sp, 4
    beq t0, zero, L11
L7:
    mv t0, s1
    addi t0, t0, 0
    addi sp, sp, -4
    sw t0, 0(sp)
L8:
    li t0, 1
    addi sp, sp, -4
    sw t0, 0(sp)
L9:
    lw t0, 0(sp)
    lw t1, 4(sp)
    slli t1, t1, 2
    sub t1, s0, t1
    sw t0, 0(t1)
    addi sp, sp, 8
L10:
    j L21
L11:
    mv t0, s1
    addi t0, t0, 0
    addi sp, sp, -4
    sw t0, 0(sp)
L12:
    mv t0, s1
    li t1, 4
    add t0, t0, t1
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    addi sp, sp, -4
    sw t0, 0(sp)
L13:
    li t0, 4
    slli t0, t0, 2
    sub sp, sp, t0
L14:
    mv t0, s1
    li t1, 4
    add t0, t0, t1
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    addi sp, sp, -4
    sw t0, 0(sp)
L15:
    li t0, 1
    addi sp, sp, -4
    sw t0, 0(sp)
L16:
    lw t1, 0(sp)
    lw t0, 4(sp)
    sub t0, t0, t1
    addi sp, sp, 4
    sw t0, 0(sp)
L17:
    li t0, 5
    slli t0, t0, 2
    add sp, sp, t0
L18:
    mv t0, s1
    addi t1, t0, 3
    slli t1, t1, 2
    sub t1, s0, t1
    lw t0, 0(t1)
    sw s1, -8(sp)
    la t1, L19
    sw t1, -12(sp)
    sw t0, -16(sp)
    sub t2, s0, sp
    addi t2, t2, 4
    srli t2, t2, 2
    mv s1, t2
    j L1
L19:
    lw t1, 0(sp)
    lw t0, 4(sp)
    mul t0, t0, t1
    addi sp, sp, 4
    sw t0, 0(sp)
L20:
    lw t0, 0(sp)
    lw t1, 4(sp)
    slli t1, t1, 2
    sub t1, s0, t1
    sw t0, 0(t1)
    addi sp, sp, 8
L21:
    slli t0, s1, 2
    sub t0, s0, t0
    lw t1, -8(t0)
    lw s1, -4(t0)
    mv sp, t0
    jalr zero, 0(t1)
L22:
    li t0, 5
    slli t0, t0, 2
    sub sp, sp, t0
L23:
    mv t0, s1
    addi t0, t0, 4
    addi sp, sp, -4
    sw t0, 0(sp)
L24:
    lw t0, 0(sp)
    addi sp, sp, -4
    sw t0, 0(sp)
L25:
    li t0, 1
    addi sp, sp, -4
    sw t0, 0(sp)
L26:
    lw t0, 0(sp)
    lw t1, 4(sp)
    slli t1, t1, 2
    sub t1, s0, t1
    sw t0, 0(t1)
    addi sp, sp, 8
L27:
    lw t0, 0(sp)
    addi sp, sp, -4
    sw t0, 0(sp)
L28:
    lw t0, 0(sp)
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    sw t0, 0(sp)
L29:
    li t0, 7
    addi sp, sp, -4
    sw t0, 0(sp)
L30:
    lw t0, 4(sp)
    lw t1, 0(sp)
    addi sp, sp, 4
    ble t0, t1, LE_TRUE_30
    li t0, 0
    j LE_END_30
LE_TRUE_30:
    li t0, 1
LE_END_30:
    sw t0, 0(sp)
L31:
    lw t0, 0(sp)
    addi sp, sp, 4
    beq t0, zero, L47
L32:
    li a0, 10
    li a7, 11
    ecall
L33:
    li t0, 4
    slli t0, t0, 2
    sub sp, sp, t0
L34:
    mv t0, s1
    li t1, 4
    add t0, t0, t1
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    addi sp, sp, -4
    sw t0, 0(sp)
L35:
    li t0, 5
    slli t0, t0, 2
    add sp, sp, t0
L36:
    mv t0, s1
    sw s1, -8(sp)
    la t1, L37
    sw t1, -12(sp)
    sw t0, -16(sp)
    sub t2, s0, sp
    addi t2, t2, 4
    srli t2, t2, 2
    mv s1, t2
    j L1
L37:
    lw a0, 0(sp)
    li a7, 1
    ecall
    addi sp, sp, 4
L38:
    lw t0, 0(sp)
    addi sp, sp, -4
    sw t0, 0(sp)
L39:
    lw t0, 0(sp)
    addi sp, sp, -4
    sw t0, 0(sp)
L40:
    lw t0, 0(sp)
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    sw t0, 0(sp)
L41:
    li t0, 1
    addi sp, sp, -4
    sw t0, 0(sp)
L42:
    lw t1, 0(sp)
    lw t0, 4(sp)
    add t0, t0, t1
    addi sp, sp, 4
    sw t0, 0(sp)
L43:
    lw t0, 0(sp)
    lw t1, 4(sp)
    slli t1, t1, 2
    sub t1, s0, t1
    sw t0, 0(t1)
    addi sp, sp, 8
L44:
    lw t0, 0(sp)
    addi sp, sp, -4
    sw t0, 0(sp)
L45:
    lw t0, 0(sp)
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    sw t0, 0(sp)
L46:
    j L29
L47:
    li t0, 1
    slli t0, t0, 2
    add sp, sp, t0
L48:
    li a7, 10
    ecall

kpl_div_zero:
    la a0, msg_div_zero
    li a7, 4
    ecall
    li a7, 10
    ecall
