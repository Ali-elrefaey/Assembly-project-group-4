.thumb_func
bsort:
push {r4, r5, lr}
subs r1, #1
outer:
cmp r1, #0
ble done
movs r2, #0
mov r3, r0
inner:
cmp r2, r1
bge next
ldr r4, [r3]
ldr r5, [r3, #4]
cmp r4, r5
ble skip
str r5, [r3]
str r4, [r3, #4]
skip:
adds r3, #4
adds r2, #1
b inner
next:
subs r1, #1
b outer
done:
pop {r4, r5, pc}
