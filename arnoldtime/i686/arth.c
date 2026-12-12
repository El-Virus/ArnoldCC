#include <stdint.h>
#include "arch.h"

#define ARCH_BITS 32
#define ELFHELPER_WANT_SYSINFO
#include "elfhelper.h"

extern void (*__kernel_vsyscall)(void);

extern int main(int argc, char *argv[]);

noreturn void __attribute__((regparm(2))) __start(uint32_t *stack, void (*atexit)(void)) {
	ELFHELPER_INIT(stack, atexit);

	__kernel_vsyscall = ehsysinfo;

	ELFHELPER_CALL_CONSTRUCTORS;

	//TODO: Parse argv
	int ret = main(ehargc, ehargv);

	ELFHELPER_CALL_DESTRUCTORS;

	_exit(ret);
}
