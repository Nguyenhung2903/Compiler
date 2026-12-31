.data
kpl_div_message: .asciz "Loi: chia cho 0!\n"
.text
.globl main
main:
    andi sp, sp, -16
    li fp, 0
    li a1, 0
    mv t0, fp
    addi sp, sp, -48
    addi fp, sp, 44
    sw t0, -4(fp)
    sw ra, -8(fp)
    sw a1, -12(fp)
    addi t3, fp, -16
    li t4, 0
    sw t4, 0(t3)
    addi t3, fp, -20
    mv t4, t3
    li t5, 1
    sw t5, 0(t4)
    mv t4, t3
    lw t4, 0(t4)
    sw t3, -24(fp)
    sw t4, -28(fp)
kpl_label_11:
    li t3, 5
    lw t0, -28(fp)
    slt t3, t3, t0
    xori t3, t3, 1
    mv a2, t3
    beq a2, zero, kpl_label_38
    lw t3, -20(fp)
    li t4, 3
    slt t3, t3, t4
    mv a2, t3
    beq a2, zero, kpl_label_24
    addi t3, fp, -16
    lw t4, -16(fp)
    li t5, 10
    add t4, t4, t5
    sw t4, 0(t3)
    j kpl_label_29
kpl_label_24:
    addi t3, fp, -16
    lw t4, -16(fp)
    li t5, 1
    add t4, t4, t5
    sw t4, 0(t3)
kpl_label_29:
    lw t0, -24(fp)
    mv t3, t0
    mv t4, t3
    mv t5, t4
    lw t5, 0(t5)
    li t6, 1
    add t5, t5, t6
    sw t5, 0(t4)
    mv t4, t3
    lw t4, 0(t4)
    sw t3, -24(fp)
    sw t4, -28(fp)
    j kpl_label_11
kpl_label_38:
kpl_label_39:
    lw t3, -16(fp)
    li t4, 25
    slt t3, t3, t4
    mv a2, t3
    beq a2, zero, kpl_label_49
    addi t3, fp, -16
    lw t4, -16(fp)
    li t5, 1
    add t4, t4, t5
    sw t4, 0(t3)
    j kpl_label_39
kpl_label_49:
    lw t3, -16(fp)
    li t4, 25
    xor t3, t3, t4
    seqz t3, t3
    mv a2, t3
    beq a2, zero, kpl_label_63
    lw t3, -20(fp)
    li t4, 5
    slt t3, t4, t3
    mv a2, t3
    beq a2, zero, kpl_label_60
    lw t3, -16(fp)
    mv a0, t3
    li a7, 1
    ecall
    j kpl_label_62
kpl_label_60:
    li t3, 0
    mv a0, t3
    li a7, 1
    ecall
kpl_label_62:
    j kpl_label_65
kpl_label_63:
    li t3, 0
    mv a0, t3
    li a7, 1
    ecall
kpl_label_65:
    li a0, 10
    li a7, 11
    ecall
    li a7, 10
    ecall
