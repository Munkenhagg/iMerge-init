#include <imerge.h>
#include <imerge-shared-functions.h>
#include <sys/types.h>
#include <sys/wait.h>

void imerge_external_service_exited(pid_t spid, int status) {
	for (size_t i = 0; i < service_tracker.count; i++) {
		if (service_tracker.services[i].pid == spid) {
			if (!service_tracker.services[i].service_info_link->daemon) {
				if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
					service_tracker.services[i].active = true;
				} else {
					service_tracker.services[i].active = false;
					if (service_tracker.services[i].restart_tries < MAX_NUM_SERVICE_RETRIES) {
						struct service_return nret = execute_service(service_tracker.services[i].service_info_link, REQUEST_START, STARTED_BY_ONESHOT_CRASH, UNIVERSAL_LOG);
						if (nret.code != 0) {
							log_msg(UNIVERSAL_LOG, "Failed to restart crashed oneshot service, attempt: %zu / %d", service_tracker.services[i].restart_tries + 1, MAX_NUM_SERVICE_RETRIES);
							service_tracker.services[i].restart_tries += 1;
							return;
						} else {
							service_tracker.services[i].active = true;
						}

					}
				}
			} else {
				if (service_tracker.services[i].restart_tries < MAX_NUM_SERVICE_RETRIES) {
					struct service_return nret = execute_service(service_tracker.services[i].service_info_link, REQUEST_START, STARTED_BY_DAEMON_EXITED, UNIVERSAL_LOG);
					if (nret.code != 0) {
						log_msg(UNIVERSAL_LOG, "Failed to restart exited daemon, attempt: %zu / %d", service_tracker.services[i].restart_tries + 1, MAX_NUM_SERVICE_RETRIES + 1);
						service_tracker.services[i].restart_tries += 1;
						continue;
					} else {
						service_tracker.services[i].active = true;
					}
				}
			}
		}
	}
	return;
}
