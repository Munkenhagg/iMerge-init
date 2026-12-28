#include <imerge.h>
#include <string.h>
#include <sys/types.h>

void track_service(struct service *svc, int code, pid_t npid) {
	bool failed = false;
	bool foundprev = false;
	if (code != 0) {
		failed = true;
	}
	size_t i = 0;
	while (i < service_tracker.count) {
		if (strcmp(service_tracker.services[i].service_info_link->displayname, svc->displayname) == 0) {
			foundprev = true;
			if (!failed) {
				service_tracker.services[i].pid = npid;
			}
			break;
		}
		i++;
	}
	if (!foundprev) {
		if (!failed) {
			service_tracker.services[service_tracker.count].active = true;
		}
		if (svc->external) {
			service_tracker.services[service_tracker.count].pid = npid;
		}
		service_tracker.services[service_tracker.count].service_info_link = svc;
		service_tracker.count++;
	} else {
		if (!failed) {
			service_tracker.services[i].active = true;
		}
		if (svc->external) {
			service_tracker.services[i].pid = npid;
		}
	}
	return;
}
