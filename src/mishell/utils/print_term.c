#include <stdio.h>
#include <stdarg.h>

#define PUR "\033[35m"
#define RST "\033[0m"

int print_pur(const char *format, ...) {
	va_list args;
	va_start(args, format);

	printf("%s", PUR);
	int result = vprintf(format, args);
	printf("%s", RST);

	va_end(args);
	return result;
}
