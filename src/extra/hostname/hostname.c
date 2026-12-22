#define _DEFAULT_SOURCE
#include <imerge.h>
#include <imerge-builtin.h>
#include <unistd.h>
#include "hostname.h"
#include <stdio.h>
#include <string.h>

struct service_return service_hostname(void) {
	FILE *hostname_file = fopen("/etc/hostname", "rb");
	if (hostname_file == NULL) {
		log_msg(UNIVERSAL_LOG, "Failed to open /etc/hostname");
		sethostname(FALLBACK_HOSTNAME, sizeof(FALLBACK_HOSTNAME));
		return FAILURE("Used FALLBACK_HOSTNAME as hostname");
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
	sethostname(hostname, i);
	return SUCCESS;
}