#include <imerge-builtin.h>
#include <imerge.h>

bool service_active(imerge_service_builtin service_function_ptr) {
	for (size_t i = 0; i < service_tracker.count; i++) {
		if (service_tracker.services[i].service_info_link->location.function_ptr == service_function_ptr) {
			if (service_tracker.services[i].active) {
				return true;
			} else {
				return false;
			}
		}
	}
	return false;
}