#define _POSIX_C_SOURCE 200809L
#include <imerge.h>
#include <imerge-shared-functions.h>
#include <unistd.h>
#include <stddef.h>
#include <fcntl.h>
#include <signal.h>
#include <stdlib.h>

int socket_pipe[2];

void setup_sigchld_reap(void) {
	if(!pipe(socket_pipe)) {
		log_msg(UNIVERSAL_LOG, "FATAL: failed to setup pipe socket for process reaping! Not continuing.");
		exit(1);
	}
	for (int i = 0; i < 2; i++) {
		fcntl(socket_pipe[i], F_SETFD, FD_CLOEXEC);
		fcntl(socket_pipe[i], F_SETFL, O_NONBLOCK);
	}
	struct sigaction sa = {0};
	sa.sa_handler = on_chld;
	sa.sa_flags = SA_RESTART | SA_NOCLDSTOP;
	sigaction(SIGCHLD, &sa, NULL);
}
