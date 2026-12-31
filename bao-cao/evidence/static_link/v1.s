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
    li t4, 3
    sw t4, 0(t3)
    addi t3, fp, -16
    sw t3, -36(fp)
    addi a0, fp, -36
    mv t0, fp
    mv a1, t0
    jal ra, kpl_proc_OUTER_1
    lw t3, -16(fp)
    mv a0, t3
    li a7, 1
    ecall
    li a0, 10
    li a7, 11
    ecall
    li a7, 10
    ecall

kpl_proc_OUTER_1:
    mv t0, fp
    addi sp, sp, -48
    addi fp, sp, 44
    sw t0, -4(fp)
    sw ra, -8(fp)
    sw a1, -12(fp)
    lw t1, 0(a0)
    sw t1, -16(fp)
    addi t3, fp, -20
    li t4, 10
    sw t4, 0(t3)
    addi a0, fp, -40
    mv t0, fp
    mv a1, t0
    jal ra, kpl_proc_INNER_2
    lw ra, -8(fp)
    addi sp, fp, 4
    lw fp, -4(fp)
    ret

kpl_proc_INNER_2:
    mv t0, fp
    addi sp, sp, -32
    addi fp, sp, 28
    sw t0, -4(fp)
    sw ra, -8(fp)
    sw a1, -12(fp)
    mv t0, fp
    lw t0, -12(t0)
    addi t3, t0, -20
    mv t0, fp
    lw t0, -12(t0)
    lw t4, -20(t0)
    mv t0, fp
    lw t0, -12(t0)
    lw t5, -16(t0)
    lw t5, 0(t5)
    add t4, t4, t5
    sw t4, 0(t3)
    mv t0, fp
    lw t0, -12(t0)
    lw t3, -16(t0)
    mv t0, fp
    lw t0, -12(t0)
    lw t4, -20(t0)
    sw t4, 0(t3)
    lw ra, -8(fp)
    addi sp, fp, 4
    lw fp, -4(fp)
    ret
