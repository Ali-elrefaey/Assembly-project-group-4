bsort:
addi a1, a1, -1
outer:
blez a1, done
li t0, 0
mv t1, a0
inner:
bge t0, a1, next
lw t2, 0(t1)
lw t3, 4(t1)
ble t2, t3, skip
sw t3, 0(t1)
sw t2, 4(t1)
skip:
addi t1, t1, 4
addi t0, t0, 1
j inner
next:
addi a1, a1, -1
j outer
done:
ret
