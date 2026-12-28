#define _DEFAULT_SOURCE
#include <imerge.h>
#include <imerge-shared-functions.h>
#include "kmodules.h"
#include <unistd.h>
#include <sys/syscall.h>
#include <fcntl.h>
#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <stdbool.h>

struct service_return service_kmodules(int action, int start, char *log) {
	(void)action;
	(void)start;
	char *modules[MAX_KERNEL_MODULES] = {0};
	int field = 0;
	int b = 0;
	int c;
	char token[256] = "";
	bool fail = false;
	bool comment = false;
	FILE *listf = fopen(KMOD_LIST_FILE, "rb");
	if (listf == NULL) {
		int errnoold = errno;
		log_msg(log, "Could not open \'%s\': ", KMOD_LIST_FILE);
		errno = errnoold;
		return FAILURE(strerror(errno));
	}
	while ((c = fgetc(listf)) != EOF) {
		if (c == '#') {
			comment = true;
		}
		if (c == '\n') {
			comment = false;
		}
		if (comment) {
			continue;
		}
		if (isspace((unsigned char)c)) {
			if (b == 0) {
				continue;
			}
			modules[field] = strdup(token);
			if (!modules[field]) {
				log_msg(log, "strdup failed: %s\n", strerror(errno));
				fail = true;
				break;
			}
			token[0] = '\0';
			field++;
			b = 0;
			if (field >= MAX_KERNEL_MODULES - 1) {
				break;
			}
			continue;
		}
		if (b < (int)sizeof(token) - 1) {
			token[b] = (char)c;
			token[b + 1] = '\0';
			b++;
		}
	}
	if (!fail && b > 0 && field < MAX_KERNEL_MODULES - 1) {
		modules[field] = strdup(token);
		if (modules[field]) {
			field++;
		}
	}
	modules[field] = NULL;
	fclose(listf);
	for (size_t i = 0; modules[i] != NULL; i++) {
		#ifdef DEBUG_BUILD
		printf("Module: %s\n", modules[i]);
		#endif
		int fdesc = open(modules[i], O_RDONLY | O_CLOEXEC);
		if (fdesc < 0) {
			log_msg(log, "Failed to open fd for kernel module %s: %s\n", modules[i], strerror(errno));
			continue;
		}
		long r = syscall(SYS_finit_module, fdesc, "", 0);
		if (r < 0 && errno != EEXIST) {
			log_msg(log, "Failed to initialize kernel module %s: %s\n", modules[i], strerror(errno));
			close(fdesc);
			continue;
		}
		close(fdesc);
	}
	for (size_t j = 0; modules[j] != NULL; j++) {
		free(modules[j]);
	}
	return SUCCESS;
}
