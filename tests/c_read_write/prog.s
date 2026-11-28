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
movs r0, #0
ldr r1, =buf
movs r2, #5
svc #0x22
svc #0x12
movs r0, #1
ldr r1, =buf
movs r2, #5
svc #0x23
svc #0x12
movs r0, #2
ldr r1, =buf
movs r2, #2
svc #0x23
movs r0, #7
ldr r1, =buf
movs r2, #2
svc #0x22
svc #0x12
movs r0, #0
ldr r1, =buf
movs r2, #50
svc #0x22
svc #0x12
movs r0, #0
ldr r1, =buf
movs r2, #50
svc #0x22
svc #0x12
svc #0x30
svc #0x40
movs r0, #3
svc #0x00
.ltorg

.data
buf: .space 64
