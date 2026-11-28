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
ldr r0, =0x7fffffff
adds r0, #1
svc #0x40
ldr r0, =0x80000000
subs r0, #1
svc #0x40
ldr r0, =0x80000000
movs r1, #1
subs r0, r1, r0
svc #0x40
movs r0, #5
cmp r0, #5
svc #0x40
movs r0, #3
cmp r0, #5
svc #0x40
movs r0, #0
svc #0x00
.ltorg
