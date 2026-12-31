addi t3, fp, -16
li a7, 5
ecall
mv t4, a0
sw t4, 0(t3)
