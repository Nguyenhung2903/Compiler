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
    mv t4, t3
    li t5, 1
    sw t5, 0(t4)
    mv t4, t3
    lw t4, 0(t4)
    sw t3, -20(fp)
    sw t4, -24(fp)
kpl_label_29:
    li t3, 7
    lw t0, -24(fp)
    slt t3, t3, t0
    xori t3, t3, 1
    mv a2, t3
    beq a2, zero, kpl_label_47
    li a0, 10
    li a7, 11
    ecall
    lw t3, -16(fp)
    sw t3, -40(fp)
    addi a0, fp, -40
    mv t0, fp
    mv a1, t0
    jal ra, kpl_proc_F_1
    mv t3, a0
    mv a0, t3
    li a7, 1
    ecall
    lw t0, -20(fp)
    mv t3, t0
    mv t4, t3
    mv t5, t4
    lw t5, 0(t5)
    li t6, 1
    add t5, t5, t6
    sw t5, 0(t4)
    mv t4, t3
    lw t4, 0(t4)
    sw t3, -20(fp)
    sw t4, -24(fp)
    j kpl_label_29
kpl_label_47:
    li a7, 10
    ecall

kpl_proc_F_1:
    mv t0, fp
    addi sp, sp, -64
    addi fp, sp, 60
    sw t0, -4(fp)
    sw ra, -8(fp)
    sw a1, -12(fp)
    lw t1, 0(a0)
    sw t1, -16(fp)
    lw t3, -16(fp)
    li t4, 0
    xor t3, t3, t4
    seqz t3, t3
    mv a2, t3
    beq a2, zero, kpl_label_11
    addi t3, fp, 0
    li t4, 1
    sw t4, 0(t3)
    j kpl_label_21
kpl_label_11:
    addi t3, fp, 0
    lw t4, -16(fp)
    sw t3, -20(fp)
    sw t4, -24(fp)
    lw t3, -16(fp)
    li t4, 1
    sub t3, t3, t4
    sw t3, -44(fp)
    addi a0, fp, -44
    mv t0, fp
    lw t0, -12(t0)
    mv a1, t0
    jal ra, kpl_proc_F_1
    mv t3, a0
    lw t0, -24(fp)
    mul t3, t0, t3
    lw t1, -20(fp)
    sw t3, 0(t1)
kpl_label_21:
    lw a0, 0(fp)
    lw ra, -8(fp)
    addi sp, fp, 4
    lw fp, -4(fp)
    ret
