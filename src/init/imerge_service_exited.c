#include <imerge.h>
#include <imerge-builtin.h>
#include <sys/types.h>
#include <sys/wait.h>

void imerge_external_service_exited(pid_t spid, int status) {
	for (size_t i = 0; i < service_tracker.count; i++) {
		if (service_tracker.services[i].pid == spid) {
			
			if (!service_tracker.services[i].daemon) {
				if (WIFEXITED(status)) {
					service_tracker.services[i].active = true;
				} else {
					service_tracker.services[i].active = false;
					if (service_tracker.services[i].restart_tries > MAX_NUM_SERVICE_RETRIES) {
						return;
					}
					service_tracker.services[i].restart_tries += 1;
					execute_service(service_tracker.services[i].service_info_link, STARTED_BY_ONESHOT_CRASH);
				}
			} else {
				if (service_tracker.services[i].restart_tries > MAX_NUM_SERVICE_RETRIES) {
					return;
				}
				service_tracker.services[i].restart_tries += 1;
				execute_service(service_tracker.services[i].service_info_link, STARTED_BY_DAEMON_EXITED);
			}
		}
	}
	return;
}