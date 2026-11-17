# prints with ecall 1 (signed), so results of 2^31 or more show as negative
# divisors of 2^31 or more may give wrong results
.data
m1: .asciz "dividend: "
m2: .asciz "divisor: "
mq: .asciz "quotient: "
mr: .asciz "remainder: "
mz: .asciz "divide by zero"
nl: .asciz "\n"
.text
.globl main
main:
la a0,m1
call read_int
mv s0,a0
la a0,m2
call read_int
mv a1,a0
mv a0,s0
beq a1,x0,div_zero
call divide
mv s0,a0
mv s1,a1
la a0,mq
mv a1,s0
call show
la a0,mr
mv a1,s1
call show
j done
div_zero:
la a0,mz
li a7,4
ecall
done:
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

divide:
li t0,0
li t1,0
li t2,31
loop:
srl t3,a0,t2
andi t3,t3,1
slli t1,t1,1
or t1,t1,t3
slli t0,t0,1
bltu t1,a1,skip
sub t1,t1,a1
ori t0,t0,1
skip:
addi t2,t2,-1
bgez t2,loop
mv a0,t0
mv a1,t1
ret
