#include <imerge.h>
#include <imerge-shared-functions.h>
#include <unistd.h>
#include <errno.h>
#include <stdlib.h>

void on_chld(int sig) {
	int e = errno;
	(void)sig;
	if (write(socket_pipe[1], "x", 1) == -1) {
		log_msg(UNIVERSAL_LOG, "Failed to write to child reaper socket! Not continuing.\n");
		exit(1);
	}
	errno = e;
	return;
}
