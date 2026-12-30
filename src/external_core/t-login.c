#include <sys/ioctl.h>
#include <fcntl.h>
#include <string.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <linux/vt.h>

int main(int argc, char **argv) {
	char name[32];
	if (setsid() < 0) {
		return 1;
	}
	int fd = open("/dev/tty2", O_RDWR | O_NOCTTY);
	if (fd < 0 || ioctl(fd, TIOCSCTTY, 0) < 0) {
		return 1;
	}
	ioctl(fd, VT_ACTIVATE, 2);
	ioctl(fd, VT_WAITACTIVE, 2);
	dup2(fd, 0);
	dup2(fd, 1);
	dup2(fd, 2);
	if (fd > 2) {
		close(fd);
	}
	ssize_t n;
	do {
		write(1, "login: ", 7);
		n = read(0, name, sizeof(name) - 1);
		if (n <= 0) return 1;
		name[n] = '\0';
		name[strcspn(name, "\n")] = '\0';
	} while (name[0] == '\0');
	execl("/bin/login", "login", "--", name, (char *)NULL);
	return 1;
}
