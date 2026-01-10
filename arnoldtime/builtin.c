#include <stdio.h>
#include <stdint.h>

int16_t __print_char(const char *string) {
	return printf("%s\n", string);
}

int16_t __print_int(int16_t i) {
	return printf("%hi\n", i);
}

int16_t __read() {
	char number[6];
	int16_t n;
	while (fgets(number, 6, stdin) == NULL || sscanf(number, "%hi", &n) != 1)
		fprintf(stderr, "Invalid Integer! Try Again:\n");

	return n;
}
