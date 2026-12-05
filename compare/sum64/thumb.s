.thumb_func
sum64:
push {r4, r5, lr}
movs r2, #0
movs r3, #0
loop_s:
ldmia r0!, {r4, r5}
adds r2, r2, r4
adcs r3, r5
subs r1, #1
bne loop_s
movs r0, r2
movs r1, r3
pop {r4, r5, pc}
