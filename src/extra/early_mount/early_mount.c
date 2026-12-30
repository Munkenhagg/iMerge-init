#include <imerge.h>
#include <imerge-shared-functions.h>
#include "early_mount.h"
#include <sys/stat.h>
#include <sys/mount.h>
#include <errno.h>

struct service_return service_early_mount(int action, int start, char *log) {
	(void)action;
	(void)log;
	if (start != STARTED_BY_INIT) {
		return FAILURE("Refusing to mount critical runtime partitions when already booted.\n");
	}
	if (mkdir("/sys", 0755) == -1 && errno != EEXIST) {
		init_die("Failed to create dir /sys!\n");
		return DIE_RETURN;
	}
	if (mkdir("/proc", 0755) == -1 && errno != EEXIST) {
		init_die("Failed to create dir /proc!\n");
		return DIE_RETURN;
	}
	if (mkdir("/dev", 0755) == -1 && errno != EEXIST) {
		init_die("Failed to create dir /dev!\n");
		return DIE_RETURN;
	}
	if (mount("proc", "/proc", "proc", MS_RELATIME, NULL) != 0 && errno != EBUSY) {
		init_die("Failed to mount /proc!\n");
		return DIE_RETURN;
	}
	if (mount("devtmpfs", "/dev", "devtmpfs", MS_NOSUID | MS_NOEXEC | MS_RELATIME, NULL) != 0 && errno != EBUSY) {
		init_die("Failed to mount /dev!\n");
		return DIE_RETURN;
	}
	if (mount("sysfs", "/sys", "sysfs", MS_RELATIME, NULL) != 0 && errno != EBUSY) {
		init_die("Failed to mount /sys!\n");
		return DIE_RETURN;
	}
	return SUCCESS;
}
