#define _POSIX_C_SOURCE 200809L
#include <imerge.h>
#include <imerge-shared-functions.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <sys/stat.h>
#include <unistd.h>
#include <poll.h>
#include <sys/time.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>

void finish_suspend(void) {
	int init_socket = socket(AF_UNIX, SOCK_SEQPACKET, 0);
	fcntl(init_socket, F_SETFD, FD_CLOEXEC);
	struct sockaddr_un socketaddr = { .sun_family = AF_UNIX, .sun_path = INIT_COMM_SOCKET_PATH };
	unlink(socketaddr.sun_path);
	mode_t old = umask(0177);
	if(bind(init_socket, (struct sockaddr *)&socketaddr, sizeof(socketaddr)) != 0) {
		log_msg(UNIVERSAL_LOG, "Failed to bind listener socket! Communication will not work.");
		log_msg(UNIVERSAL_LOG, strerror(errno));
	}
	umask(old);
	listen(init_socket, 8);
	struct pollfd p[2] = { { .fd = init_socket, .events = POLLIN }, { .fd = socket_pipe[0], .events = POLLIN } };

	bool init_death = false;
	for (;;) {
		if (poll(p, 2, -1) <= 0) {
			continue;
		}
		if (p[1].revents & POLLIN) {
			reap_children();
		}
		if (!(p[0].revents & POLLIN)) {
			continue;
		}
		int c = accept(init_socket, NULL, NULL);
		if (c < 0) {
			continue;
		}
		fcntl(c, F_SETFD, FD_CLOEXEC);
		struct timeval tv = { .tv_sec = 1 };
		setsockopt(c, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));
		setsockopt(c, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));
		char buf[256];
		char socklog[4096] = {0};
		ssize_t n = recv(c, buf, sizeof(buf) - 1, 0);
		if (n > 0) {
			buf[n] = '\0';
			if (decode_socket_command(socklog, buf) != 0) {
				init_death = true;
			}
			if (socklog[0] == '\0') {
				send(c, "No response.\n", 13, MSG_NOSIGNAL);
			}
			send(c, socklog, strlen(socklog), MSG_NOSIGNAL);
		}
		if (init_death) {
			return;
		}
		close(c);
	}
}
