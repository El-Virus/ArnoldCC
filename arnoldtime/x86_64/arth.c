#include <stddef.h>
#include <stdint.h>
#include "arch.h"

extern int main(int argc, char *argv[]);

noreturn void __start(const uint64_t *stack, void (*atexit)(void)) {
	int argc = stack[0];
	char **argv = (void *)&stack[1];

	//TODO: Parse argv
	int ret = main(argc, argv);

	if (atexit)
		atexit();

	_exit(ret);
}
