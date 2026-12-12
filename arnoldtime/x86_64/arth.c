#include <stdint.h>
#include "arch.h"

#define ARCH_BITS 64
#define ELFWALKER_SKIP_AUXV
#include "elfhelper.h"

extern int main(int argc, char *argv[]);

noreturn void __start(const uint64_t *stack, void (*atexit)(void)) {
	ELFHELPER_INIT(stack, atexit);

	ELFHELPER_CALL_CONSTRUCTORS;

	//TODO: Parse argv
	int ret = main(ehargc, ehargv);

	ELFHELPER_CALL_DESTRUCTORS;

	_exit(ret);
}
