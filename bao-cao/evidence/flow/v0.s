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
    addi t0, t0, 4
    addi sp, sp, -4
    sw t0, 0(sp)
L3:
    li t0, 0
    addi sp, sp, -4
    sw t0, 0(sp)
L4:
    lw t0, 0(sp)
    lw t1, 4(sp)
    slli t1, t1, 2
    sub t1, s0, t1
    sw t0, 0(t1)
    addi sp, sp, 8
L5:
    mv t0, s1
    addi t0, t0, 5
    addi sp, sp, -4
    sw t0, 0(sp)
L6:
    lw t0, 0(sp)
    addi sp, sp, -4
    sw t0, 0(sp)
L7:
    li t0, 1
    addi sp, sp, -4
    sw t0, 0(sp)
L8:
    lw t0, 0(sp)
    lw t1, 4(sp)
    slli t1, t1, 2
    sub t1, s0, t1
    sw t0, 0(t1)
    addi sp, sp, 8
L9:
    lw t0, 0(sp)
    addi sp, sp, -4
    sw t0, 0(sp)
L10:
    lw t0, 0(sp)
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    sw t0, 0(sp)
L11:
    li t0, 5
    addi sp, sp, -4
    sw t0, 0(sp)
L12:
    lw t0, 4(sp)
    lw t1, 0(sp)
    addi sp, sp, 4
    ble t0, t1, LE_TRUE_12
    li t0, 0
    j LE_END_12
LE_TRUE_12:
    li t0, 1
LE_END_12:
    sw t0, 0(sp)
L13:
    lw t0, 0(sp)
    addi sp, sp, 4
    beq t0, zero, L38
L14:
    mv t0, s1
    li t1, 5
    add t0, t0, t1
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    addi sp, sp, -4
    sw t0, 0(sp)
L15:
    li t0, 3
    addi sp, sp, -4
    sw t0, 0(sp)
L16:
    lw t0, 4(sp)
    lw t1, 0(sp)
    addi sp, sp, 4
    blt t0, t1, LT_TRUE_16
    li t0, 0
    j LT_END_16
LT_TRUE_16:
    li t0, 1
LT_END_16:
    sw t0, 0(sp)
L17:
    lw t0, 0(sp)
    addi sp, sp, 4
    beq t0, zero, L24
L18:
    mv t0, s1
    addi t0, t0, 4
    addi sp, sp, -4
    sw t0, 0(sp)
L19:
    mv t0, s1
    li t1, 4
    add t0, t0, t1
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    addi sp, sp, -4
    sw t0, 0(sp)
L20:
    li t0, 10
    addi sp, sp, -4
    sw t0, 0(sp)
L21:
    lw t1, 0(sp)
    lw t0, 4(sp)
    add t0, t0, t1
    addi sp, sp, 4
    sw t0, 0(sp)
L22:
    lw t0, 0(sp)
    lw t1, 4(sp)
    slli t1, t1, 2
    sub t1, s0, t1
    sw t0, 0(t1)
    addi sp, sp, 8
L23:
    j L29
L24:
    mv t0, s1
    addi t0, t0, 4
    addi sp, sp, -4
    sw t0, 0(sp)
L25:
    mv t0, s1
    li t1, 4
    add t0, t0, t1
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    addi sp, sp, -4
    sw t0, 0(sp)
L26:
    li t0, 1
    addi sp, sp, -4
    sw t0, 0(sp)
L27:
    lw t1, 0(sp)
    lw t0, 4(sp)
    add t0, t0, t1
    addi sp, sp, 4
    sw t0, 0(sp)
L28:
    lw t0, 0(sp)
    lw t1, 4(sp)
    slli t1, t1, 2
    sub t1, s0, t1
    sw t0, 0(t1)
    addi sp, sp, 8
L29:
    lw t0, 0(sp)
    addi sp, sp, -4
    sw t0, 0(sp)
L30:
    lw t0, 0(sp)
    addi sp, sp, -4
    sw t0, 0(sp)
L31:
    lw t0, 0(sp)
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    sw t0, 0(sp)
L32:
    li t0, 1
    addi sp, sp, -4
    sw t0, 0(sp)
L33:
    lw t1, 0(sp)
    lw t0, 4(sp)
    add t0, t0, t1
    addi sp, sp, 4
    sw t0, 0(sp)
L34:
    lw t0, 0(sp)
    lw t1, 4(sp)
    slli t1, t1, 2
    sub t1, s0, t1
    sw t0, 0(t1)
    addi sp, sp, 8
L35:
    lw t0, 0(sp)
    addi sp, sp, -4
    sw t0, 0(sp)
L36:
    lw t0, 0(sp)
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    sw t0, 0(sp)
L37:
    j L11
L38:
    li t0, 1
    slli t0, t0, 2
    add sp, sp, t0
L39:
    mv t0, s1
    li t1, 4
    add t0, t0, t1
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    addi sp, sp, -4
    sw t0, 0(sp)
L40:
    li t0, 25
    addi sp, sp, -4
    sw t0, 0(sp)
L41:
    lw t0, 4(sp)
    lw t1, 0(sp)
    addi sp, sp, 4
    blt t0, t1, LT_TRUE_41
    li t0, 0
    j LT_END_41
LT_TRUE_41:
    li t0, 1
LT_END_41:
    sw t0, 0(sp)
L42:
    lw t0, 0(sp)
    addi sp, sp, 4
    beq t0, zero, L49
L43:
    mv t0, s1
    addi t0, t0, 4
    addi sp, sp, -4
    sw t0, 0(sp)
L44:
    mv t0, s1
    li t1, 4
    add t0, t0, t1
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    addi sp, sp, -4
    sw t0, 0(sp)
L45:
    li t0, 1
    addi sp, sp, -4
    sw t0, 0(sp)
L46:
    lw t1, 0(sp)
    lw t0, 4(sp)
    add t0, t0, t1
    addi sp, sp, 4
    sw t0, 0(sp)
L47:
    lw t0, 0(sp)
    lw t1, 4(sp)
    slli t1, t1, 2
    sub t1, s0, t1
    sw t0, 0(t1)
    addi sp, sp, 8
L48:
    j L39
L49:
    mv t0, s1
    li t1, 4
    add t0, t0, t1
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    addi sp, sp, -4
    sw t0, 0(sp)
L50:
    li t0, 25
    addi sp, sp, -4
    sw t0, 0(sp)
L51:
    lw t0, 4(sp)
    lw t1, 0(sp)
    addi sp, sp, 4
    beq t0, t1, EQ_TRUE_51
    li t0, 0
    j EQ_END_51
EQ_TRUE_51:
    li t0, 1
EQ_END_51:
    sw t0, 0(sp)
L52:
    lw t0, 0(sp)
    addi sp, sp, 4
    beq t0, zero, L63
L53:
    mv t0, s1
    li t1, 5
    add t0, t0, t1
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    addi sp, sp, -4
    sw t0, 0(sp)
L54:
    li t0, 5
    addi sp, sp, -4
    sw t0, 0(sp)
L55:
    lw t0, 4(sp)
    lw t1, 0(sp)
    addi sp, sp, 4
    bgt t0, t1, GT_TRUE_55
    li t0, 0
    j GT_END_55
GT_TRUE_55:
    li t0, 1
GT_END_55:
    sw t0, 0(sp)
L56:
    lw t0, 0(sp)
    addi sp, sp, 4
    beq t0, zero, L60
L57:
    mv t0, s1
    li t1, 4
    add t0, t0, t1
    slli t0, t0, 2
    sub t0, s0, t0
    lw t0, 0(t0)
    addi sp, sp, -4
    sw t0, 0(sp)
L58:
    lw a0, 0(sp)
    li a7, 1
    ecall
    addi sp, sp, 4
L59:
    j L62
L60:
    li t0, 0
    addi sp, sp, -4
    sw t0, 0(sp)
L61:
    lw a0, 0(sp)
    li a7, 1
    ecall
    addi sp, sp, 4
L62:
    j L65
L63:
    li t0, 0
    addi sp, sp, -4
    sw t0, 0(sp)
L64:
    lw a0, 0(sp)
    li a7, 1
    ecall
    addi sp, sp, 4
L65:
    li a0, 10
    li a7, 11
    ecall
L66:
    li a7, 10
    ecall

kpl_div_zero:
    la a0, msg_div_zero
    li a7, 4
    ecall
    li a7, 10
    ecall
