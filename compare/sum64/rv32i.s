sum64:
li t0, 0
li t1, 0
loop_s:
lw t2, 0(a0)
lw t3, 4(a0)
add t0, t0, t2
sltu t4, t0, t2
add t1, t1, t3
add t1, t1, t4
addi a0, a0, 8
addi a1, a1, -1
bnez a1, loop_s
mv a0, t0
mv a1, t1
ret
