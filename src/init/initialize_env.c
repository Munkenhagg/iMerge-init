#include <imerge.h>
#include <stddef.h>

char **initialize_env(void) {
	static char path[] = "PATH=/usr/bin:/bin:/sbin:/usr/sbin";
	static char term[] = "TERM=linux";
	static char home[] = "HOME=/root";
	static char user[] = "USER=root";
	static char tmpdir[] = "TMPDIR=/tmp";
	static char *out[] = { path, term, home, user, tmpdir, NULL };
	return out;
}