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
ldr r2, =null
bl samp
mov r8, r4
mov r9, r5
ldr r2, =nullb
bl samp
mov r0, r8
subs r4, r4, r0
mov r0, r9
subs r5, r5, r0
mov r0, r8
subs r0, r0, r4
mov r8, r0
mov r0, r9
subs r0, r0, r5
mov r9, r0
ldr r0, =tab
mov r10, r0
row:
mov r3, r10
ldr r0, [r3]
cmp r0, #0
beq end
svc #0x11
ldr r2, [r3, #4]
ldr r6, [r3, #8]
ldr r7, [r3, #12]
bl samp
mov r0, r8
subs r4, r4, r0
mov r0, r9
subs r5, r5, r0
movs r0, #32
svc #0x10
mov r0, r4
svc #0x12
movs r0, #32
svc #0x10
mov r0, r5
svc #0x12
movs r0, #32
svc #0x10
movs r0, #100
muls r0, r5
movs r1, #0
dv:
cmp r0, r4
blo dd
subs r0, r0, r4
adds r1, #1
b dv
dd:
movs r0, #0
dh:
cmp r1, #100
blo dp
subs r1, #100
adds r0, #1
b dh
dp:
svc #0x12
movs r0, #46
svc #0x10
cmp r1, #10
bhs d2
movs r0, #48
svc #0x10
d2:
mov r0, r1
svc #0x12
movs r0, #10
svc #0x10
movs r0, #16
add r10, r0
b row
end:
movs r0, #0
svc #0x00

@ r2 = function, r6 r7 = its arguments
@ r4 = instructions and r5 = cycles between the two samples
samp:
push {lr}
svc #0x30
mov r4, r0
svc #0x31
mov r5, r0
mov r0, r6
mov r1, r7
blx r2
svc #0x31
subs r5, r0, r5
svc #0x30
subs r4, r0, r4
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
strl:
mov r1, r0
loop_sl:
ldrb r2, [r1]
adds r1, #1
cmp r2, #0
bne loop_sl
subs r0, r1, r0
subs r0, #1
bx lr

.thumb_func
bsort:
push {r4, r5, lr}
subs r1, #1
outer:
cmp r1, #0
ble done
movs r2, #0
mov r3, r0
inner:
cmp r2, r1
bge next
ldr r4, [r3]
ldr r5, [r3, #4]
cmp r4, r5
ble skip
str r5, [r3]
str r4, [r3, #4]
skip:
adds r3, #4
adds r2, #1
b inner
next:
subs r1, #1
b outer
done:
pop {r4, r5, pc}

.thumb_func
fib:
cmp r0, #2
blt base
push {r4, r5, lr}
movs r4, r0
subs r0, #1
bl fib
movs r5, r0
subs r0, r4, #2
bl fib
adds r0, r0, r5
pop {r4, r5, pc}
base:
bx lr

.thumb_func
sum64:
push {r4, r5, lr}
movs r2, #0
movs r3, #0
loop_s:
ldmia r0!, {r4, r5}
adds r2, r2, r4
adcs r3, r5
subs r1, #1
bne loop_s
movs r0, r2
movs r1, r3
pop {r4, r5, pc}


.section .rodata
.align 2
tab:
.word s1, strl, str, 0
.word s2, bsort, arr, 20
.word s3, fib, 15, 0
.word s4, sum64, arr64, 16
.word 0
s1: .asciz "strlen"
s2: .asciz "bsort"
s3: .asciz "fib"
s4: .asciz "sum64"
str: .asciz "ali, aly & sandra - csce2303 m0 iss, fall 2026"
.align 2
arr64: .word 0xffffff00, 0x3, 0xa5a50000, 0x10000, 0x80000001, 0x7ffffffe, 0xf00d, 0x0, 0xffff0000, 0xffffffff, 0x2303aced, 0xaac, 0x9c400000, 0x7, 0xc3500001, 0x1000000, 0x7fffffff, 0x2303, 0x101, 0x0, 0xeeeeeeee, 0x11, 0x80000000, 0x40000000, 0x12ab34cd, 0x2, 0xfffffff7, 0x0, 0x6e000000, 0x20, 0xb0b0b0b0, 0xb

.data
arr: .word 17, -4, 2303, 88, -150, 6, 731, 0, -29, 412, 55, -1000, 3, 96, 260, -8, 14, 1203, -77, 39
