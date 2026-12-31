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
    addi t3, fp, -20
    li a7, 5
    ecall
    mv t4, a0
    sw t4, 0(t3)
    addi t3, fp, -16
    lw t4, -20(fp)
    li t5, 10
    add t4, t4, t5
    sw t4, 0(t3)
    lw t3, -16(fp)
    mv a0, t3
    li a7, 1
    ecall
    li a0, 10
    li a7, 11
    ecall
    li a7, 10
    ecall
