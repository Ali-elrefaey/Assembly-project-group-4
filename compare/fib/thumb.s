.thumb_func
fib:
cmp r0, #2
blt base
push {r4, r5, lr}
movs r4, r0
subs r0, #1
bl fib
movs r5, r0
subs r0, r4, #2
bl fib
adds r0, r0, r5
pop {r4, r5, pc}
base:
bx lr
