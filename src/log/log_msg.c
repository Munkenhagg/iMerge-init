#define _POSIX_C_SOURCE 200809L
#include <imerge.h>
#include <imerge-shared-functions.h>
#include <stdio.h>
#include <string.h>
#include <stdarg.h>

void log_msg(char *var, const char *frmt , ...) {
	char buf[1024];
	va_list args;
	va_start(args, frmt);
	int written = vsnprintf(buf, sizeof(buf), frmt, args);
	va_end(args);
	if (written < 0) {
		return;
	}
	fputs(buf, stdout);
	if (var == NULL || PER_SESSION_LOG_SIZE == 0) {
		return;
	}
	size_t used = strnlen(var, PER_SESSION_LOG_SIZE);
	if (used >= PER_SESSION_LOG_SIZE - 1) {
		return;
	}
	size_t avail = PER_SESSION_LOG_SIZE - used;
	size_t copy_len = (size_t)written < sizeof(buf) ? (size_t)written : sizeof(buf) - 1;
	if (copy_len >= avail) {
		copy_len = avail - 1;
	}
	memcpy(var + used, buf, copy_len);
	var[used + copy_len] = '\0';
	return;
}
