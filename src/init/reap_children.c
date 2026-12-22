#include <imerge.h>
#include <sys/wait.h>
#include <unistd.h>

void reap_children(void) {
	char junk[64];
	while (read(socket_pipe[0], junk, sizeof(junk)) > 0) {
	}
	int status;
	pid_t pid;
	while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
		imerge_external_service_exited(pid, status);
	}
}