
#include <setjmp.h>

int setjmp(jmp_buf in);
asm ("\
setjmp:                         \
	movq %rbx, 0(%rdi);         /* rdi is jmp_buf, save callee-saved regs */\
	movq %rbp, 8(%rdi);	\
	movq %r12, 16(%rdi);	\
	movq %r13, 24(%rdi);	\
	movq %r14, 32(%rdi);	\
	movq %r15, 40(%rdi);	\
	leaq 8(%rsp), %rdx;         /* rsp as it will be after our ret */\
	movq %rdx, 48(%rdi);	\
	movq (%rsp), %rdx;          /* return address */\
	movq %rdx, 56(%rdi);	\
	xorl %eax, %eax;            /* setjmp returns 0 */\
	ret;"
);

void longjmp(jmp_buf in, int value);
asm("\
longjmp:                        \
	movl %esi, %eax;            /* eax = value */\
	testl %eax, %eax;           \
	jne 1f;                     \
	movl $1, %eax;              /* longjmp(in, 0) must return 1 */\
1:                              \
	movq 0(%rdi), %rbx;         /* rdi is the jmp_buf, restore regs */\
	movq 8(%rdi), %rbp;\
	movq 16(%rdi), %r12; \
	movq 24(%rdi), %r13;\
	movq 32(%rdi), %r14;\
	movq 40(%rdi), %r15;\
	movq 48(%rdi), %rsp;\
	jmp *56(%rdi);              /* jump to saved return address */\
	"
);
