.data
p1: .asciz "a: "
p2: .asciz "b: "
o: .asciz "gcd = "
.text
.globl main
main:
la a0,p1
li a7,4
ecall
li a7,5
ecall
mv s0,a0
la a0,p2
li a7,4
ecall
li a7,5
ecall
mv a1,a0
mv a0,s0
call gcd
mv t0,a0
la a0,o
li a7,4
ecall
mv a0,t0
li a7,1
ecall
li a7,10
ecall

gcd:
beq a0,a1,done
bgtu a0,a1,big
sub a1,a1,a0
j gcd
big:
sub a0,a0,a1
j gcd
done:
ret
