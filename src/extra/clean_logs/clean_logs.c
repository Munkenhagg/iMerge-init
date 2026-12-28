#include <imerge.h>
#include <imerge-shared-defs.h>
#include <imerge-shared-functions.h>
#include "clean_logs.h"
#include <glob.h>
#include <stddef.h>
#include <unistd.h>

struct service_return service_clean_logs(int action, int start, char *log) {
	(void)action;
	(void)start;
	(void)log;
	glob_t g = {0};
	if (glob(LOG_DIR LOG_GLOB, 0, NULL, &g) == 0) {
		for (size_t i = 0; i + KEEP_LOGS < g.gl_pathc; i++) {
			unlink(g.gl_pathv[i]);
		}
	}
	return SUCCESS;
}
