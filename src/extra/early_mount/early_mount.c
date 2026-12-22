#include <imerge.h>
#include <imerge-builtin.h>
#include "early_mount.h"
#include <sys/stat.h>
#include <sys/mount.h>
#include <errno.h>

struct service_return early_mount(void) {
	if (mkdir("/sys", 0755) == -1 && errno != EEXIST) {
		init_die("Failed to create dir /sys!\n");
		return FAILURE("Failed to create dir /sys");
	}
	if (mkdir("/proc", 0755) == -1 && errno != EEXIST) {
		init_die("Failed to create dir /proc!\n");
		return FAILURE("Failed to create dir /proc"); 
	}
	if (mkdir("/dev", 0755) == -1 && errno != EEXIST) {
		init_die("Failed to create dir /dev!\n"); 
		return FAILURE("Failed to create dir /dev");
	}
	if (mount("proc", "/proc", "proc", MS_RELATIME, NULL) != 0 && errno != EBUSY) {
		init_die("Failed to mount /proc!\n");
		return FAILURE("Failed to mount /dev as proc");
	}
	if (mount("devtmpfs", "/dev", "devtmpfs", MS_NOSUID | MS_NOEXEC | MS_RELATIME, NULL) != 0) {
		init_die("Failed to mount /dev!\n");
		return FAILURE("Failed to mount /dev as devtmpfs");
	}
	if (mount("sysfs", "/sys", "sysfs", MS_RELATIME, NULL) != 0) {
		init_die("Failed to mount /sys!\n");
		return FAILURE("Failed to mount /sys as sysfs");
	}
	return SUCCESS;
}