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
movs r0, #65
svc #0x10
svc #0x7f
movs r0, #0
svc #0x00
