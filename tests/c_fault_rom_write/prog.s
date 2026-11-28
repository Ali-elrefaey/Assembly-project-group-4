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
ldr r0, =msg
svc #0x11
ldr r0, =0x100
movs r1, #1
str r1, [r0, #0]
movs r0, #0
svc #0x00
.ltorg

.section .rodata
msg: .asciz "before\n"
