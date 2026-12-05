.thumb_func
strl:
mov r1, r0
loop_sl:
ldrb r2, [r1]
adds r1, #1
cmp r2, #0
bne loop_sl
subs r0, r1, r0
subs r0, #1
bx lr
