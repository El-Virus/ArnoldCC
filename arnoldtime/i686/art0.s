.globl _start
_start:
	xor %ebp, %ebp
	mov %esp, %eax
	call __start
	hlt

.globl _exit
_exit:
	mov 4(%esp), %ebx
	mov $1, %eax
	int $0x80
	hlt
