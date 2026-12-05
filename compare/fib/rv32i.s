fib:
li t0, 2
bltu a0, t0, base
addi sp, sp, -12
sw ra, 8(sp)
sw a0, 4(sp)
addi a0, a0, -1
jal fib
sw a0, 0(sp)
lw a0, 4(sp)
addi a0, a0, -2
jal fib
lw t0, 0(sp)
add a0, a0, t0
lw ra, 8(sp)
addi sp, sp, 12
base:
ret
