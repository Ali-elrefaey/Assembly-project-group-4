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
ldr r0, =buf
ldr r1, =0x11111111
ldr r2, =0x22222222
ldr r3, =0x33333333
stmia r0!, {r1, r2, r3}
ldr r0, =buf
ldmia r0, {r0, r1}
svc #0x13
movs r0, r1
svc #0x13
ldr r4, =buf
ldmia r4!, {r1, r2}
mov r0, r4
svc #0x13
movs r0, #0
svc #0x00
.ltorg

.data
buf: .word 0, 0, 0, 0
