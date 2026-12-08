.syntax unified
.cpu cortex-m0
.thumb
.text
.global popcount32
.thumb_func
popcount32:
movs r1,r0
beq done
movs r0,#0
loop:
adds r0,#1
subs r2,r1,#1
ands r1,r2
bne loop
done:
bx lr
