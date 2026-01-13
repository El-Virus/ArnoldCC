#ifndef ARCH_H
#define ARCH_H

#include <stdnoreturn.h>

noreturn void _exit(int error_code);

#ifdef CARCH
#include <errno.h>
extern long __thread __syscall_ret;
long syscall(long sysno, ...);
#define __syscall(sysno, ...) ((__syscall_ret = syscall(sysno __VA_OPT__(,) __VA_ARGS__)) == -1 ? -errno : __syscall_ret)
#else
long __syscall(long sysno, ...);
#endif

#endif /* ARCH_H */
