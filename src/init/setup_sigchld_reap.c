#define _POSIX_C_SOURCE 200809L
#include <imerge.h>
#include <unistd.h>
#include <stddef.h>
#include <fcntl.h>
#include <signal.h>

int socket_pipe[2];

void setup_sigchld_reap(void) {
	pipe(socket_pipe);
	for (int i = 0; i < 2; i++) {
		fcntl(socket_pipe[i], F_SETFD, FD_CLOEXEC);
		fcntl(socket_pipe[i], F_SETFL, O_NONBLOCK);
	}
	struct sigaction sa = {0};
	sa.sa_handler = on_chld;
	sa.sa_flags = SA_RESTART | SA_NOCLDSTOP;
	sigaction(SIGCHLD, &sa, NULL);
}