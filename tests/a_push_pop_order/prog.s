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
movs r0, #1
movs r1, #2
movs r2, #3
movs r3, #4
push {r0, r1, r2, r3}
ldr r0, [sp, #0]
svc #0x12
ldr r0, [sp, #12]
svc #0x12
pop {r3}
pop {r0, r1, r2}
svc #0x12
mov r0, r3
svc #0x12
bl f
movs r0, #0
svc #0x00

.thumb_func
f:
push {r4, lr}
movs r4, #9
mov r0, r4
svc #0x12
pop {r4, pc}
