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
    li a7, 5
    ecall
    mv t4, a0
    sw t4, 0(t3)
    addi t3, fp, -20
    li a7, 5
    ecall
    mv t4, a0
    sw t4, 0(t3)
    addi t3, fp, -16
    addi t4, fp, -20
    sw t3, -40(fp)
    sw t4, -44(fp)
    addi a0, fp, -40
    mv t0, fp
    mv a1, t0
    jal ra, kpl_proc_SWAP_1
    lw t3, -16(fp)
    mv a0, t3
    li a7, 1
    ecall
    li a0, 10
    li a7, 11
    ecall
    lw t3, -20(fp)
    mv a0, t3
    li a7, 1
    ecall
    li a0, 10
    li a7, 11
    ecall
    li a7, 10
    ecall

kpl_proc_SWAP_1:
    mv t0, fp
    addi sp, sp, -48
    addi fp, sp, 44
    sw t0, -4(fp)
    sw ra, -8(fp)
    sw a1, -12(fp)
    lw t1, 0(a0)
    sw t1, -16(fp)
    lw t1, -4(a0)
    sw t1, -20(fp)
    addi t3, fp, -24
    lw t4, -16(fp)
    lw t4, 0(t4)
    sw t4, 0(t3)
    lw t3, -16(fp)
    lw t4, -20(fp)
    lw t4, 0(t4)
    sw t4, 0(t3)
    lw t3, -20(fp)
    lw t4, -24(fp)
    sw t4, 0(t3)
    lw ra, -8(fp)
    addi sp, fp, 4
    lw fp, -4(fp)
    ret
