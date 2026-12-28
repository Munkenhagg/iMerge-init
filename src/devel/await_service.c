#define _POSIX_C_SOURCE 200809L
#include <imerge.h>
#include <imerge-shared-defs.h>
#include <imerge-shared-functions.h>
#include <string.h>
#include <time.h>

NO_DISCARD int await_service(char *name) {
	struct service *svc = {0};
	for (size_t i = 0; i < service_tracker.count; i++) {
		if (strcmp(service_tracker.services[i].service_info_link->displayname, name) == 0) {
			svc = service_tracker.services[i].service_info_link;
			break;
		}
	}
	if (svc == NULL) {
		return -1;
	}
	struct service_return r = execute_service(svc, REQUEST_START, STARTED_BY_INIT, UNIVERSAL_LOG);
	if (r.code != 0) {
		log_msg(UNIVERSAL_LOG, "Failed to execute dependency service! expect coming failures");
		return -1;
	}
	struct timespec ts = { 0, TIMER_LATENCY_MS * 1000000L };
	while (!service_active(name)) {
		nanosleep(&ts, NULL);
	}
	return 0;
}
