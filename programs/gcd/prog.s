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
ldr r0, =p1
svc #0x11
svc #0x15
mov r4, r0
ldr r0, =p2
svc #0x11
svc #0x15
mov r1, r0
mov r0, r4
bl gcd
mov r4, r0
ldr r0, =o
svc #0x11
mov r0, r4
svc #0x12
movs r0, #0
svc #0x00

.thumb_func
gcd:
cmp r0, r1
beq done
bhi big
subs r1, r1, r0
b gcd
big:
subs r0, r0, r1
b gcd
done:
bx lr
.ltorg

.section .rodata
p1: .asciz "a: "
p2: .asciz "b: "
o: .asciz "gcd = "
