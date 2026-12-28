#define _DEFAULT_SOURCE
#include <imerge.h>
#include <imerge-shared-functions.h>
#include <unistd.h>
#include "hostname.h"
#include <stdio.h>
#include <string.h>
#include <errno.h>

struct service_return service_hostname(int action, int start, char *log) {
	if (action == REQUEST_START) {
		if (start == STARTED_BY_ONESHOT_CRASH) {
			return SAFE_FAILURE("Not attempting to set hostname again because of crash.\n");
		}
		log_msg(log, "Using /etc/hostname for hostname\n");
		FILE *hostname_file = fopen("/etc/hostname", "rb");
		if (hostname_file == NULL) {
			log_msg(log, "\nFailed to open /etc/hostname\n");
			if (sethostname(FALLBACK_HOSTNAME, sizeof(FALLBACK_HOSTNAME)) != 0) {
				log_msg(log, "Failed to set hostname:");
				return FAILURE(strerror(errno));
			}
			return SAFE_FAILURE("Used FALLBACK_HOSTNAME as hostname\n");
		}
		int c;
		size_t i = 0;
		char hostname[64];
		while (i + 1 < sizeof(hostname) && (c = fgetc(hostname_file)) != EOF) {
			hostname[i++] = (char)c;
		}
		hostname[i] = '\0';
		while (i > 0 && (hostname[i - 1] == '\n' || hostname[i - 1] == '\r')) {
			hostname[--i] = '\0';
		}
		fclose(hostname_file);
		#ifdef DEBUG_BUILD
		log_msg(log, "Hostname from file: %s\n", hostname);
		#endif
		if (sethostname(hostname, i) != 0) {
			log_msg(log, "\nFailed to set hostname: ");
			return FAILURE(strerror(errno));
		}
	} else if (action == REQUEST_STOP) {
		return SAFE_FAILURE("Will not attempt to stop hostname in any way.");
	}

	return SUCCESS;

}
