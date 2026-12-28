#include <imerge.h>
#include <stdlib.h>

void release_svc_entry(struct service *svc) {
	for (size_t o = 0; o < service_tracker.count; o++) {
		if (service_tracker.services[o].service_info_link == svc) {
			return;
		}
	}
	if (svc->external) {
		free(svc->location.external_path);
	}
	free(svc->displayname);
	free(svc);
}
