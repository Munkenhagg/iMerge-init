#define _POSIX_C_SOURCE 200809L
#include <imerge.h>
#include <imerge-shared-functions.h>
#include <string.h>
#include <signal.h>

int stop_edaemon(struct service *svc) {
	pid_t pid = 0;
	for (size_t i = 0; i < service_tracker.count; i++) {
		if (strcmp(service_tracker.services[i].service_info_link->displayname, svc->displayname) == 0) {
			pid = service_tracker.services[i].pid;
		}
	}
	if (pid == 0) {
		return -1;
	}
	if (pid > 1) {
		kill(-pid, SIGTERM);
		kill(-pid, SIGHUP);
	}
	return 0;
}
