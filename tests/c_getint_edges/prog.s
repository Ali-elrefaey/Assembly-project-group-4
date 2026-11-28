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
movs r4, #6
1:
svc #0x15
svc #0x12
movs r0, #124
svc #0x10
svc #0x14
svc #0x13
movs r0, #10
svc #0x10
subs r4, #1
bne 1b
movs r0, #0
svc #0x00
