#include <imerge.h>
#include <imerge-shared-functions.h>
#include <stdio.h>
#include <stddef.h>

int save_log(const char *filepath, char *log) {
	if (filepath == NULL || log == NULL) {
		log_msg(UNIVERSAL_LOG, "Not enough arguments to save_log!\n");
		return -1;
	}
	FILE *f = fopen(filepath, "w");
	if (f == NULL) {
		log_msg(UNIVERSAL_LOG, "Failed to open log path!\n");
		return -2;
	}
	fprintf(f, "%s", log);
	fflush(f);
	fclose(f);
	return 0;
}
