#include <errno.h>
#include <sys/syscall.h>
#include <sys/types.h>
#include "arch.h"
#include "stdc.h"

static char number[] = "-32768\n";

int16_t __print_char(const char *string) {
	size_t len = __strlen(string);
	long n = __syscall(SYS_write, 1, string, len);
	__syscall(SYS_write, 1, "\n", 1);
	return n;
}

int16_t __print_int(int16_t num) {
	uint8_t start = __ns_itoa(num, number);
	return __syscall(SYS_write, 1, &number[start], sizeof(number) - start - 1);
}

static const char invalid_integer[]		= "Invalid integer! Try again:\n";
static const char eof_on_non_integer[]	= "End of input while reading integer\n";
static const char syscall_err_read[]	= "Unexpected system-signaled error while reading integer\n";

int16_t __read() {
	while (true) {
		uint8_t idx = 0;
		while (idx < sizeof(number) - 2) {
			//TODO: Given that chars aren't pushed into the buffer until \n, try to optimize by performing blocking + non-blocking
			ssize_t ret = __syscall(SYS_read, 0, &number[idx], 1);
			if (ret == -EINTR) {
				continue;
			} else if (ret == 0) {
				number[idx] = '\n';
				if (__ns_str_is_int16(number))
					break;
				__syscall(SYS_write, 2, eof_on_non_integer, sizeof(eof_on_non_integer) - 1);
				_exit(1);
			} else if (ret != 1) {
				__syscall(SYS_write, 2, syscall_err_read, sizeof(syscall_err_read) - 1);
				_exit(1);
			}
			if (number[idx] == '\n')
				break;
			idx++;
		}

		if (idx == sizeof(number) - 2) {
			char c;
			ssize_t ret;
			do {
				ret = __syscall(SYS_read, 0, &c, 1);
			} while (ret == -EINTR);
			if (ret != 0 && c != '\n') {
				number[0] = '!';
				do {
					ret = __syscall(SYS_read, 0, &c, 1);
					if (ret == 1 || ret == -EINTR)
						continue;

					if (ret == 0) {
						__syscall(SYS_write, 2, eof_on_non_integer, sizeof(eof_on_non_integer) - 1);
						_exit(1);
					}

					__syscall(SYS_write, 2, syscall_err_read, sizeof(syscall_err_read) - 1);
					_exit(1);
				} while (c != '\n');
			}
		}

		if (__ns_str_is_int16(number))
			break;

		__syscall(SYS_write, 2, invalid_integer, sizeof(invalid_integer) - 1);
	}

	return __ns_atoi16(number);
}
