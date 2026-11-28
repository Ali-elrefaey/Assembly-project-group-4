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
ldr r1, =0x80ff7f01
str r1, [r0, #0]
ldrb r2, [r0, #3]
mov r0, r2
svc #0x12
movs r0, #10
svc #0x10
ldr r0, =buf
movs r3, #3
ldrsb r2, [r0, r3]
mov r0, r2
svc #0x12
movs r0, #10
svc #0x10
ldr r0, =buf
movs r3, #2
ldrsh r2, [r0, r3]
mov r0, r2
svc #0x12
movs r0, #10
svc #0x10
ldr r0, =buf
ldrh r2, [r0, #2]
mov r0, r2
svc #0x12
movs r0, #10
svc #0x10
ldr r0, =buf
movs r1, #0xab
strb r1, [r0, #1]
ldr r1, =0x1234
strh r1, [r0, #2]
ldr r0, [r0, #0]
svc #0x13
movs r0, #0
svc #0x00
.ltorg

.data
buf: .word 0
