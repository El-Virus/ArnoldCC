#ifndef STDC_H
#define STDC_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

size_t __strlen(const char *str);
uint8_t __ns_itoa(int16_t num, char *str);
bool __ns_str_is_int16(const char *str);
int16_t __ns_atoi16(const char *str);

#endif /* STDC_H */
