.section .text

.global _start
.weak _init
.weak _fini

_start:
	# Set up end of the stack frame linked list.
	xorq %rbp, %rbp
	pushq %rbp # rip=0
	pushq %rbp # rbp=0
	movq %rsp, %rbp

	# We need those in a moment when we call main.
	pushq %rsi # argv
	pushq %rdi # argc

	# Run the global constructors, if the program provides any.
	movq $_init, %rax
	testq %rax, %rax
	je 1f
	call *%rax
1:
	# Restore argc and argv.
	popq %rdi
	popq %rsi

	# Run main
	call main

	# Keep the exit code in a callee-saved register across _fini.
	movq %rax, %rbx

	# Run the global destructors, if any.
	movq $_fini, %rax
	testq %rax, %rax
	je 2f
	call *%rax
2:
	# Terminate the process with the exit code.
	# sys_exit (0): rdi = syscall number, rsi = status
	movq %rbx, %rsi
	xorq %rdi, %rdi
	int $0xf0
	hlt
.size _start, . - _start
