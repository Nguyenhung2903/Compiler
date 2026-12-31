mv t0, s1
addi t0, t0, 6
addi sp, sp, -4
sw t0, 0(sp)
mv t0, s1
li t1, 4
add t0, t0, t1
slli t0, t0, 2
sub t0, s0, t0
lw t0, 0(t0)
addi sp, sp, -4
sw t0, 0(sp)
