#include "stdc.h"
#include <stdbool.h>

size_t __strlen(const char *str) {
	size_t len = 0;
	while (*str) {
		len++;
		str++;
	}
	return len;
}

uint8_t __ns_itoa(int16_t num, char *str) {
	bool sign = num < 0;

	if (sign) {
		num = -num;
	} else if (num == 0) {
		str[5] = '0';
		return 5;
	}

	uint8_t digits = 0;
	for (uint16_t n = num; n; n /= 10)
		str[5 - digits++] = n % 10 + '0';

	if (sign)
		str[5 - digits] = '-';

	return 6 - digits - sign;
}

inline uint32_t __ns_atou32(const char *str) {
	uint32_t num = 0;
	for (uint8_t i = 0; i < 10; i++) {
		if (str[i] == '\n')
			break;

		num *= 10;
		num += str[i] - '0';
	}

	return num;
}

int16_t __ns_atoi16(const char *str) {
	bool sign = (str[0] == '-');
	uint32_t num = __ns_atou32(&str[sign]);
	
	if (sign)
		return -num;
	return num;
}

inline int __isdigit(int ch) {
	return (ch >= '0' && ch <= '9');
}

bool __ns_str_is_int16(const char *str) {
	bool sign = (str[0] == '-');
	if (!__isdigit(str[sign]))
		return false;

	for (uint8_t i = sign + 1; i < 5 + sign; i++) {
		if (str[i] == '\n')
			break;
		if (!__isdigit(str[i]))
			return false;
	}

	uint32_t num = __ns_atou32(&str[sign]);
	return (num < 32768 + sign);
}
