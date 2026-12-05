@ main(void) is not used: entry is _start.
.syntax unified
.cpu cortex-m0
.thumb

.section .vectors, "a"
.word 0x20040000
.word _start

.text
.thumb_func
.global _start
_start:
svc #0x43
ldr r4, =arr
movs r5, #8
fill:
svc #0x32
str r0, [r4]
adds r4, #4
subs r5, #1
bne fill
ldr r0, =arr
movs r1, #32
svc #0x41
ldr r0, =arr
movs r1, #8
svc #0x42
bl bsort
svc #0x43
ldr r0, =arr
movs r1, #32
svc #0x41
movs r0, #0
svc #0x00
.ltorg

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

.data
arr: .space 32
