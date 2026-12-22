#include <imerge.h>
#include <sys/types.h>

void imerge_service_exited(pid_t pid, int status) {
	(void)pid;
	(void)status;
	return;
}