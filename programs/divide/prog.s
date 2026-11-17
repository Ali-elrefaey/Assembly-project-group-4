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
ldr r0, =m1
bl read_int
mov r4, r0
ldr r0, =m2
bl read_int
mov r1, r0
mov r0, r4
cmp r1, #0
beq div_zero
bl divide
mov r4, r0
mov r5, r1
ldr r0, =mq
mov r1, r4
bl show
ldr r0, =mr
mov r1, r5
bl show
b done
div_zero:
ldr r0, =mz
svc #0x11
done:
movs r0, #0
svc #0x00

.thumb_func
read_int:
svc #0x11
svc #0x15
bx lr

.thumb_func
show:
svc #0x11
mov r0, r1
svc #0x12
ldr r0, =nl
svc #0x11
bx lr

.thumb_func
divide:
push {r4, lr}
movs r2, #0
movs r3, #0
movs r4, #32
loop:
lsls r0, r0, #1
adcs r3, r3
lsls r2, r2, #1
cmp r3, r1
bcc skip
subs r3, r3, r1
adds r2, #1
skip:
subs r4, #1
bne loop
mov r0, r2
mov r1, r3
pop {r4, pc}
.ltorg

.section .rodata
m1: .asciz "dividend: "
m2: .asciz "divisor: "
mq: .asciz "quotient: "
mr: .asciz "remainder: "
mz: .asciz "divide by zero"
nl: .asciz "\n"
