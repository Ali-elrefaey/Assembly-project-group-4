strl:
mv t0, a0
loop_sl:
lbu t1, 0(t0)
addi t0, t0, 1
bnez t1, loop_sl
sub a0, t0, a0
addi a0, a0, -1
ret
