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
ldr r7, =0x80000001
movs r6, #0
1:
ldr r5, =amt
ldrb r5, [r5, r6]
mov r0, r7
lsls r0, r5
svc #0x40
mov r0, r7
lsrs r0, r5
svc #0x40
mov r0, r7
asrs r0, r5
svc #0x40
mov r0, r7
rors r0, r5
svc #0x40
adds r6, #1
cmp r6, #5
bne 1b
mov r0, r7
lsrs r0, r0, #32
svc #0x40
mov r0, r7
asrs r0, r0, #32
svc #0x40
movs r0, #0
svc #0x00
.ltorg
amt: .byte 0, 31, 32, 33, 255
.align 1
