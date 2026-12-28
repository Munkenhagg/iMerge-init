#include <imerge.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

char **initialize_env(char *log_file) {
	static char path[] = "PATH=/usr/bin:/bin:/sbin:/usr/sbin";
	static char term[] = "TERM=linux";
	static char home[] = "HOME=/root";
	static char user[] = "USER=root";
	static char tmpdir[] = "TMPDIR=/tmp";
	char **out = calloc(7, sizeof *out);   // 7 pointers, not 7*64 bytes
	if (!out) {
		return NULL;
	}
	out[0] = path;
	out[1] = term;
	out[2] = home;
	out[3] = user;
	out[4] = tmpdir;
	if (log_file) {
		static char log_env[128];
		snprintf(log_env, sizeof log_env, "IMERGE_LOG_FILE=%s", log_file);
		out[5] = log_env;
	}
	return out;
}
