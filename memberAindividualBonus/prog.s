@ main(void) is not used: entry is _start.
.syntax unified
.cpu cortex-m0
.thumb

.section .vectors,"a"
.word 0x20040000
.word _start

.text
.thumb_func
.global _start
_start:
ldr r2,=null
bl measure
mov r8,r4
mov r9,r5
ldr r2,=nullb
bl measure
mov r0,r8
subs r4,r4,r0
mov r0,r9
subs r5,r5,r0
mov r0,r8
subs r0,r0,r4
mov r8,r0
mov r0,r9
subs r0,r0,r5
mov r9,r0
ldr r0,=ins
mov r10,r0
next:
mov r3,r10
ldr r6,[r3]
ldr r0,=ins_end
cmp r3,r0
beq exit
mov r0,r6
svc #0x13
ldr r2,=mine
bl show
ldr r2,=gcc
bl show
movs r0,#10
svc #0x10
movs r0,#4
add r10,r0
b next
exit:
movs r0,#0
svc #0x00

show:
push {lr}
bl measure
mov r0,r8
subs r4,r4,r0
mov r0,r9
subs r5,r5,r0
movs r0,#32
svc #0x10
mov r0,r7
svc #0x12
movs r0,#32
svc #0x10
mov r0,r4
svc #0x12
movs r0,#32
svc #0x10
mov r0,r5
svc #0x12
pop {pc}

measure:
push {lr}
svc #0x30
mov r4,r0
svc #0x31
mov r5,r0
mov r0,r6
blx r2
mov r7,r0
svc #0x31
subs r5,r0,r5
svc #0x30
subs r4,r0,r4
pop {pc}
.ltorg

.thumb_func
null:
bx lr

.thumb_func
nullb:
b nb1
nb1:
bx lr

.thumb_func
mine:
movs r1,r0
beq done
movs r0,#0
loop:
adds r0,#1
subs r2,r1,#1
ands r1,r2
bne loop
done:
bx lr

.thumb_func
gcc:
movs r3,r0
movs r0,#0
cmp r3,#0
beq .L1
movs r1,#1
.L3:
movs r2,r1
ands r2,r3
adds r0,r0,r2
lsrs r3,r3,#1
bne .L3
.L1:
bx lr



.section .rodata
.align 2
ins:
.word 0x00000000,0x00000001,0x80000000,0xFFFFFFFF,0xAAAAAAAA
.word 0x55555555,0x12345678,0x0000FFFF,0x7FFFFFFF,0x00000903
ins_end:
