#include <imerge-shared-defs.h>
#include <imerge.h>
#include "rw_root.h"
#include <imerge-shared-functions.h>
#include <sys/mount.h>

struct service_return service_remount_rw_root(int action, int start, char *log) {
	(void)start;
	if (action == REQUEST_START) {
		if (mount(NULL, "/", NULL, MS_REMOUNT, NULL) != 0) {
			return SAFE_FAILURE("Failed to remount root as read-write!\n");
		}
		log_msg(log, "Root successfully remounted as read-write\n");
		return SUCCESS;
	} else {
		log_msg(log, "remount to ro instead of rw for remount_rw_root due to signaled REQUEST_STOP\n");
		if (mount(NULL, "/", NULL, MS_REMOUNT, NULL) != 0) {
			return SAFE_FAILURE("Failed to remount root as read-only!");
		}
		log_msg(log, "Successfully remounted root as read-only");
		return SUCCESS;
	}
}
