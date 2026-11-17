# step must be positive, otherwise count and sum are 0
.data
m1: .asciz "first: "
m2: .asciz "last: "
m3: .asciz "step: "
mc: .asciz "count: "
ms: .asciz "sum: "
nl: .asciz "\n"
.text
.globl main
main:
la a0,m1
call read_int
mv s0,a0
la a0,m2
call read_int
mv s1,a0
la a0,m3
call read_int
mv a2,a0
mv a0,s0
mv a1,s1
call count_sum
mv s0,a0
mv s1,a1
la a0,mc
mv a1,s0
call show
la a0,ms
mv a1,s1
call show
li a7,10
ecall

read_int:
li a7,4
ecall
li a7,5
ecall
ret

show:
mv t0,a1
li a7,4
ecall
mv a0,t0
li a7,1
ecall
la a0,nl
li a7,4
ecall
ret

count_sum:
li t0,0
li t1,0
ble a2,x0,done
loop:
bgt a0,a1,done
addi t0,t0,1
add t1,t1,a0
add a0,a0,a2
j loop
done:
mv a0,t0
mv a1,t1
ret
