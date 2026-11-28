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
ldr r4, =tbl
movs r5, #0
1:
lsls r6, r5, #2
ldr r3, [r4, r6]
movs r0, #10
blx r3
svc #0x12
movs r0, #32
svc #0x10
adds r5, #1
cmp r5, #3
bne 1b
ldr r3, =inc
movs r0, #1
mov lr, r3
blx lr
svc #0x12
movs r0, #0
svc #0x00
.ltorg

.thumb_func
dbl:
adds r0, r0, r0
bx lr
.thumb_func
inc:
adds r0, #1
bx lr
.thumb_func
neg:
rsbs r0, r0, #0
bx lr

.section .rodata
.align 2
tbl: .word dbl, inc, neg
