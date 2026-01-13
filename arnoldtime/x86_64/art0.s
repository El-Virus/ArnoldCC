.globl _start
_start:
	xor %rbp, %rbp
	mov %rsp, %rdi
	mov %rdx, %rsi
	call __start
	hlt

.globl _exit
_exit:
	mov $60, %rax
	syscall
	hlt
