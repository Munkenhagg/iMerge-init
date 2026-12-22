#include <imerge.h>
#include <stdio.h>
#include <string.h>

void log_msg(char *var, const char *log) {
	printf("%s", log);
	if (var == NULL) {
		return;
	}
	size_t u = strlen(log);
	snprintf(var + u, sizeof(var) - u, "%s", log);
	return;
} 