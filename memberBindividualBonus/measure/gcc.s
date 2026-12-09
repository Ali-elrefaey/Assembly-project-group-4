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
ldr r6, =tab
movs r7, #10
next:
ldr r4, [r6]
svc #0x30
mov r5, r0
mov r0, r4
bl popcount32
mov r4, r0
svc #0x30
subs r0, r0, r5
svc #0x12
movs r0, #32
svc #0x10
mov r0, r4
svc #0x12
movs r0, #10
svc #0x10
adds r6, #4
subs r7, #1
bne next
movs r0, #0
svc #0x00
.ltorg

.thumb_func
.text
.thumb_func
popcount32:
movs	r3, r0
movs	r0, #0
cmp	r3, #0
beq	.L1
movs	r1, #1
.L3:
movs	r2, r1
ands	r2, r3
adds	r0, r0, r2
lsrs	r3, r3, #1
bne	.L3
.L1:
bx	lr

.section .rodata
.align 2
tab: .word 0x00000000, 0x00000001, 0x00000006, 0x0000f0f0, 0x12345678, 0x80000000, 0x7fffffff, 0xaaaaaaaa, 0xffffffff, 0x2303aced
