#include <imerge.h>
#include <sys/types.h>

void imerge_external_service_exited(pid_t spid, int status) {
	for (size_t i = 0; i < service_tracker.count; i++) {
		if (service_tracker.services[i].pid == spid) {
			service_tracker.services[i].active = false;
			if (service_tracker.services[i].daemon) {
				if (service_tracker.services[i].restart_tries >= MAX_NUM_SERVICE_RETRIES) {
					return;
				}
				service_tracker.services[i].restart_tries += 1;
				execute_service(service_tracker.services[i].service_info_link);
			}
		}
	}
	return;
}