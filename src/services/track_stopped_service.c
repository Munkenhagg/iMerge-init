#include <imerge.h>
#include <imerge-shared-functions.h>

void track_stopped_service(struct service *svc, int code) {
	if (code == SERVICE_NOT_STOPPING) {
		return;
	}
	for (size_t i = 0; i < service_tracker.count; i++) {
		if (service_tracker.services[i].service_info_link == svc) {
			service_tracker.services[i].active = false;
			service_tracker.services[i].pid = 0;
		}
	}
}
