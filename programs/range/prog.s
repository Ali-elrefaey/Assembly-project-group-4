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
ldr r0, =m1
bl read_int
mov r4, r0
ldr r0, =m2
bl read_int
mov r5, r0
ldr r0, =m3
bl read_int
mov r2, r0
mov r0, r4
mov r1, r5
bl count_sum
mov r4, r0
mov r5, r1
ldr r0, =mc
mov r1, r4
bl show
ldr r0, =ms
mov r1, r5
bl show
movs r0, #0
svc #0x00

.thumb_func
read_int:
svc #0x11
svc #0x15
bx lr

.thumb_func
show:
svc #0x11
mov r0, r1
svc #0x12
ldr r0, =nl
svc #0x11
bx lr

.thumb_func
count_sum:
push {r4, lr}
movs r3, #0
movs r4, #0
cmp r2, #0
ble done
loop:
cmp r0, r1
bgt done
adds r3, #1
adds r4, r4, r0
adds r0, r0, r2
b loop
done:
mov r0, r3
mov r1, r4
pop {r4, pc}
.ltorg

.section .rodata
m1: .asciz "first: "
m2: .asciz "last: "
m3: .asciz "step: "
mc: .asciz "count: "
ms: .asciz "sum: "
nl: .asciz "\n"
