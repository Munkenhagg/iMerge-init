#include <imerge-shared-functions.h>
#include <imerge.h>
#include <string.h>

bool service_active(char *name) {
	for (size_t i = 0; i < service_tracker.count; i++) {
		if (strcmp(service_tracker.services[i].service_info_link->displayname, name) == 0) {
			if (service_tracker.services[i].active) {
				return true;
			} else {
				return false;
			}
		}
	}
	return false;
}
