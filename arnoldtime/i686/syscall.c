#include <stdarg.h>

void (*__kernel_vsyscall)(void);

long __syscall(long sysno, ...) {
	va_list args;
	va_start(args, sysno);

	long a0 = va_arg(args, long);
	long a1 = va_arg(args, long);
	long a2 = va_arg(args, long);
	long a3 = va_arg(args, long);
	long a4 = va_arg(args, long);
#ifndef __clang__
	register long a5 __asm__("ebp") = va_arg(args, long);
#else
	long a5 = va_arg(args, long);
#endif

	va_end(args);

	long ret;
	asm volatile(
#ifndef __clang__
		"call *__kernel_vsyscall"
#else
		"xchg %7, %%ebp\n"
		"call *__kernel_vsyscall\n"
		"xchg %7, %%ebp"
#endif
		: "=a"(ret)
		: "a"(sysno), "b"(a0), "c"(a1), "d"(a2), "S"(a3), "D"(a4), "r"(a5)
	);

	return ret;
}
