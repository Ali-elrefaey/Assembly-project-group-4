	.file	"func.c"
	.option nopic
	.attribute arch, "rv32i2p1"
	.attribute unaligned_access, 0
	.attribute stack_align, 16
	.text
	.align	2
	.globl	strl
	.type	strl, @function
strl:
	lbu	a5,0(a0)
	beq	a5,zero,.L4
	mv	a5,a0
.L3:
	lbu	a4,1(a5)
	addi	a5,a5,1
	bne	a4,zero,.L3
	sub	a0,a5,a0
	ret
.L4:
	li	a0,0
	ret
	.size	strl, .-strl
	.ident	"GCC: (xPack GNU RISC-V Embedded GCC x86_64) 13.2.0"
