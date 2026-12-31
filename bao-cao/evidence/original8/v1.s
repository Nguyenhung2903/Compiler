.data
kpl_div_message: .asciz "Loi: chia cho 0!\n"
.text
.globl main
main:
    andi sp, sp, -16
    li fp, 0
    li a1, 0
    mv t0, fp
    li t2, -4080
    add sp, sp, t2
    li t2, 4076
    add fp, sp, t2
    sw t0, -4(fp)
    sw ra, -8(fp)
    sw a1, -12(fp)
    addi t3, fp, -20
    li a7, 5
    ecall
    mv t4, a0
    sw t4, 0(t3)
    addi t3, fp, -16
    li a7, 5
    ecall
    mv t4, a0
    sw t4, 0(t3)
    addi t3, fp, -24
    li a7, 5
    ecall
    mv t4, a0
    sw t4, 0(t3)
    li t2, -4028
    add t3, fp, t2
    mv t4, t3
    li t5, 0
    sw t5, 0(t4)
    mv t4, t3
    lw t4, 0(t4)
    li t2, -4044
    add t2, fp, t2
    sw t3, 0(t2)
    li t2, -4048
    add t2, fp, t2
    sw t4, 0(t2)
kpl_label_17:
    lw t3, -20(fp)
    li t4, 1
    sub t3, t3, t4
    li t2, -4048
    add t2, fp, t2
    lw t0, 0(t2)
    slt t3, t3, t0
    xori t3, t3, 1
    mv a2, t3
    beq a2, zero, kpl_label_88
    li t2, -4032
    add t3, fp, t2
    mv t4, t3
    li t5, 0
    sw t5, 0(t4)
    mv t4, t3
    lw t4, 0(t4)
    li t2, -4048
    add t2, fp, t2
    sw t3, 0(t2)
    li t2, -4052
    add t2, fp, t2
    sw t4, 0(t2)
kpl_label_28:
    lw t3, -16(fp)
    li t4, 1
    sub t3, t3, t4
    li t2, -4052
    add t2, fp, t2
    lw t0, 0(t2)
    slt t3, t3, t0
    xori t3, t3, 1
    mv a2, t3
    beq a2, zero, kpl_label_78
    li t2, -4036
    add t3, fp, t2
    mv t4, t3
    li t5, 0
    sw t5, 0(t4)
    mv t4, t3
    lw t4, 0(t4)
    li t2, -4052
    add t2, fp, t2
    sw t3, 0(t2)
    li t2, -4056
    add t2, fp, t2
    sw t4, 0(t2)
kpl_label_39:
    lw t3, -24(fp)
    li t4, 1
    sub t3, t3, t4
    li t2, -4056
    add t2, fp, t2
    lw t0, 0(t2)
    slt t3, t3, t0
    xori t3, t3, 1
    mv a2, t3
    beq a2, zero, kpl_label_68
    addi t3, fp, -28
    li t2, -4028
    add t2, fp, t2
    lw t4, 0(t2)
    li t5, 100
    mul t4, t4, t5
    slli t2, t4, 2
    sub t3, t3, t2
    li t2, -4032
    add t2, fp, t2
    lw t4, 0(t2)
    li t5, 10
    mul t4, t4, t5
    slli t2, t4, 2
    sub t3, t3, t2
    li t2, -4036
    add t2, fp, t2
    lw t4, 0(t2)
    li t5, 1
    mul t4, t4, t5
    slli t2, t4, 2
    sub t3, t3, t2
    li a7, 5
    ecall
    mv t4, a0
    sw t4, 0(t3)
    li t2, -4052
    add t2, fp, t2
    lw t0, 0(t2)
    mv t3, t0
    mv t4, t3
    mv t5, t4
    lw t5, 0(t5)
    li t6, 1
    add t5, t5, t6
    sw t5, 0(t4)
    mv t4, t3
    lw t4, 0(t4)
    li t2, -4052
    add t2, fp, t2
    sw t3, 0(t2)
    li t2, -4056
    add t2, fp, t2
    sw t4, 0(t2)
    j kpl_label_39
kpl_label_68:
    li t2, -4048
    add t2, fp, t2
    lw t0, 0(t2)
    mv t3, t0
    mv t4, t3
    mv t5, t4
    lw t5, 0(t5)
    li t6, 1
    add t5, t5, t6
    sw t5, 0(t4)
    mv t4, t3
    lw t4, 0(t4)
    li t2, -4048
    add t2, fp, t2
    sw t3, 0(t2)
    li t2, -4052
    add t2, fp, t2
    sw t4, 0(t2)
    j kpl_label_28
kpl_label_78:
    li t2, -4044
    add t2, fp, t2
    lw t0, 0(t2)
    mv t3, t0
    mv t4, t3
    mv t5, t4
    lw t5, 0(t5)
    li t6, 1
    add t5, t5, t6
    sw t5, 0(t4)
    mv t4, t3
    lw t4, 0(t4)
    li t2, -4044
    add t2, fp, t2
    sw t3, 0(t2)
    li t2, -4048
    add t2, fp, t2
    sw t4, 0(t2)
    j kpl_label_17
kpl_label_88:
    li t2, -4040
    add t3, fp, t2
    li t4, 0
    sw t4, 0(t3)
    li t2, -4028
    add t3, fp, t2
    mv t4, t3
    li t5, 0
    sw t5, 0(t4)
    mv t4, t3
    lw t4, 0(t4)
    li t2, -4044
    add t2, fp, t2
    sw t3, 0(t2)
    li t2, -4048
    add t2, fp, t2
    sw t4, 0(t2)
kpl_label_98:
    lw t3, -20(fp)
    li t4, 1
    sub t3, t3, t4
    li t2, -4048
    add t2, fp, t2
    lw t0, 0(t2)
    slt t3, t3, t0
    xori t3, t3, 1
    mv a2, t3
    beq a2, zero, kpl_label_172
    li t2, -4032
    add t3, fp, t2
    mv t4, t3
    li t5, 0
    sw t5, 0(t4)
    mv t4, t3
    lw t4, 0(t4)
    li t2, -4048
    add t2, fp, t2
    sw t3, 0(t2)
    li t2, -4052
    add t2, fp, t2
    sw t4, 0(t2)
kpl_label_109:
    lw t3, -16(fp)
    li t4, 1
    sub t3, t3, t4
    li t2, -4052
    add t2, fp, t2
    lw t0, 0(t2)
    slt t3, t3, t0
    xori t3, t3, 1
    mv a2, t3
    beq a2, zero, kpl_label_162
    li t2, -4036
    add t3, fp, t2
    mv t4, t3
    li t5, 0
    sw t5, 0(t4)
    mv t4, t3
    lw t4, 0(t4)
    li t2, -4052
    add t2, fp, t2
    sw t3, 0(t2)
    li t2, -4056
    add t2, fp, t2
    sw t4, 0(t2)
kpl_label_120:
    lw t3, -24(fp)
    li t4, 1
    sub t3, t3, t4
    li t2, -4056
    add t2, fp, t2
    lw t0, 0(t2)
    slt t3, t3, t0
    xori t3, t3, 1
    mv a2, t3
    beq a2, zero, kpl_label_152
    li t2, -4040
    add t3, fp, t2
    li t2, -4040
    add t2, fp, t2
    lw t4, 0(t2)
    addi t5, fp, -28
    li t2, -4028
    add t2, fp, t2
    lw t6, 0(t2)
    li t0, 100
    li t2, -4072
    add t2, fp, t2
    sw t0, 0(t2)
    li t2, -4072
    add t2, fp, t2
    lw t1, 0(t2)
    mul t6, t6, t1
    slli t2, t6, 2
    sub t5, t5, t2
    li t2, -4032
    add t2, fp, t2
    lw t6, 0(t2)
    li t0, 10
    li t2, -4072
    add t2, fp, t2
    sw t0, 0(t2)
    li t2, -4072
    add t2, fp, t2
    lw t1, 0(t2)
    mul t6, t6, t1
    slli t2, t6, 2
    sub t5, t5, t2
    li t2, -4036
    add t2, fp, t2
    lw t6, 0(t2)
    li t0, 1
    li t2, -4072
    add t2, fp, t2
    sw t0, 0(t2)
    li t2, -4072
    add t2, fp, t2
    lw t1, 0(t2)
    mul t6, t6, t1
    slli t2, t6, 2
    sub t5, t5, t2
    lw t5, 0(t5)
    add t4, t4, t5
    sw t4, 0(t3)
    li t2, -4052
    add t2, fp, t2
    lw t0, 0(t2)
    mv t3, t0
    mv t4, t3
    mv t5, t4
    lw t5, 0(t5)
    li t6, 1
    add t5, t5, t6
    sw t5, 0(t4)
    mv t4, t3
    lw t4, 0(t4)
    li t2, -4052
    add t2, fp, t2
    sw t3, 0(t2)
    li t2, -4056
    add t2, fp, t2
    sw t4, 0(t2)
    j kpl_label_120
kpl_label_152:
    li t2, -4048
    add t2, fp, t2
    lw t0, 0(t2)
    mv t3, t0
    mv t4, t3
    mv t5, t4
    lw t5, 0(t5)
    li t6, 1
    add t5, t5, t6
    sw t5, 0(t4)
    mv t4, t3
    lw t4, 0(t4)
    li t2, -4048
    add t2, fp, t2
    sw t3, 0(t2)
    li t2, -4052
    add t2, fp, t2
    sw t4, 0(t2)
    j kpl_label_109
kpl_label_162:
    li t2, -4044
    add t2, fp, t2
    lw t0, 0(t2)
    mv t3, t0
    mv t4, t3
    mv t5, t4
    lw t5, 0(t5)
    li t6, 1
    add t5, t5, t6
    sw t5, 0(t4)
    mv t4, t3
    lw t4, 0(t4)
    li t2, -4044
    add t2, fp, t2
    sw t3, 0(t2)
    li t2, -4048
    add t2, fp, t2
    sw t4, 0(t2)
    j kpl_label_98
kpl_label_172:
    li t2, -4040
    add t2, fp, t2
    lw t3, 0(t2)
    mv a0, t3
    li a7, 1
    ecall
    li a7, 10
    ecall
