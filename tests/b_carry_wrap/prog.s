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
ldr r0, =0xffffffff
movs r1, #1
adds r0, r0, r1
svc #0x40
movs r2, #0
adcs r2, r2
mov r0, r2
svc #0x12
ldr r0, =0xffffffff
ldr r1, =0xffffffff
movs r2, #0
movs r3, #1
adds r0, r0, r3
adcs r1, r2
svc #0x40
movs r0, #0
svc #0x00
.ltorg
