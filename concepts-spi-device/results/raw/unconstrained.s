	.file	"unconstrained.cpp"
	.text
	.section	.text.startup,"ax",@progbits
	.p2align 4
	.globl	main
	.type	main, @function
main:
.LFB4351:
	.cfi_startproc
	xorl	%eax, %eax
	ret
	.cfi_endproc
.LFE4351:
	.size	main, .-main
	.ident	"GCC: (Debian 10.2.1-6) 10.2.1 20210110"
	.section	.note.GNU-stack,"",@progbits
