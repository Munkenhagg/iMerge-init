#define _POSIX_C_SOURCE 200809L
#include <imerge.h>
#include <time.h>
#include <stdio.h>

void handle_die(void) {
	struct timespec ts;
	struct tm tm;
	char stamp[32];
	char path[256];
	clock_gettime(CLOCK_REALTIME, &ts);
	localtime_r(&ts.tv_sec, &tm);
	strftime(stamp, sizeof stamp, "%Y-%m-%d_%H-%M-%S", &tm);
	snprintf(path, sizeof path, "/var/log/imerge-init/imerge-init-%s.log", stamp);
	save_log(path, UNIVERSAL_LOG);
	return;
}
