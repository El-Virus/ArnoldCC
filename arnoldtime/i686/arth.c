#include <stddef.h>
#include <stdint.h>
#include <elf.h>
#include "arch.h"

extern void (*__kernel_vsyscall)(void);

extern int main(int argc, char *argv[]);

noreturn void __attribute__((regparm(2))) __start(uint32_t *stack, void (*atexit)(void)) {
	int argc = stack[0];
	char **argv = (void *)&stack[1];

	//assert(stack[1 + argc] == 0);
	char **envp = (void *)&stack[2 + argc];

	size_t envc = 0;
	for (uint32_t *env = (void *)envp; *env; env++)
		envc++;

	//assert(stack[2 + argc + envc] == 0);
	Elf32_auxv_t *auxvec = (void *)&stack[3 + argc + envc];

	for (Elf32_auxv_t *aux = auxvec; aux->a_type != AT_NULL; aux++) {
		if (aux->a_type == AT_SYSINFO) {
			__kernel_vsyscall = (void *)aux->a_un.a_val;
			break;
		}
	}

	//TODO: Parse argv
	int ret = main(argc, argv);

	if (atexit)
		atexit();

	_exit(ret);
}
