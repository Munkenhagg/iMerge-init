#include <imerge.h>
#include <imerge-shared-functions.h>

void init_die(const char *msg) {
	die.now = true;
	die.reason = msg;
}
