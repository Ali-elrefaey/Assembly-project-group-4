	.cpu cortex-m0
	.arch armv6s-m
	.fpu softvfp
	.eabi_attribute 20, 1
	.eabi_attribute 21, 1
	.eabi_attribute 23, 3
	.eabi_attribute 24, 1
	.eabi_attribute 25, 1
	.eabi_attribute 26, 1
	.eabi_attribute 30, 2
	.eabi_attribute 34, 0
	.eabi_attribute 18, 4
	.file	"func.c"
	.text
	.align	1
	.p2align 2,,3
	.global	popcount32
	.syntax unified
	.code	16
	.thumb_func
	.type	popcount32, %function
popcount32:
	@ args = 0, pretend = 0, frame = 0
	@ frame_needed = 0, uses_anonymous_args = 0
	@ link register save eliminated.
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
	@ sp needed
	bx	lr
	.size	popcount32, .-popcount32
	.ident	"GCC: (xPack GNU Arm Embedded GCC x86_64) 13.2.1 20231009"
