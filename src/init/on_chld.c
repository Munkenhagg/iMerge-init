#include <imerge.h>
#include <unistd.h>
#include <errno.h>

void on_chld(int sig) {
	int e = errno;
	(void)sig;
	write(socket_pipe[1], "x", 1);
	errno = e;
	return;
}