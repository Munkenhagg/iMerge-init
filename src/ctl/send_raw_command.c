#include <imerge-ctl.h>
#include <imerge-shared-defs.h>
#include <sys/socket.h>
#include <unistd.h>
#include <sys/un.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>

int send_raw_command(const char *op, char *args) {
	int fd = socket(AF_UNIX, SOCK_SEQPACKET, 0);
	struct sockaddr_un addr = { .sun_family = AF_UNIX, .sun_path = INIT_COMM_SOCKET_PATH };
	if (fd < 0 || connect(fd, (struct sockaddr *)&addr, sizeof(addr)) != 0) {
		printf("Error: failed to open unix socket. Make sure imerge-init is installed and used as the current init system and that your kernel supports unix sockets: %s\n", strerror(errno));
		return -1;
	}
	char cmd[64 + MAX_PER_SERVICE];
	snprintf(cmd, sizeof(cmd), "%s %s", op, args);
	if (send(fd, cmd, strlen(cmd), MSG_NOSIGNAL) < 0) {
		printf("Failed to send data to socket: %s\n", strerror(errno));
	}
	char retmsg[4096];
	ssize_t n = recv(fd, retmsg, sizeof(retmsg), 0);
	if (n < 0) {
		printf("Failed to receive data from socket: %s\n", strerror(errno));
	} else {
		retmsg[n] = '\0';
		puts(retmsg);
	}
	close(fd);
	return 0;
}
