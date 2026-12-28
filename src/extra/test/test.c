#include <imerge.h>
#include <imerge-shared-functions.h>
#include "test.h"

struct service_return service_test(int action, int start, char *log) {
	if (action == REQUEST_STOP) {
		return (struct service_return){ SERVICE_NOT_STOPPING, "Cannot stop test." };
	}
	if (start == STARTED_BY_INIT) {
		log_msg(log, "`test` is in your imerge-init init configuration!!! Currently harmless but please remove as this service should only be ran from userspace and would otherwise conflict with boot. Continuing boot");
		return SUCCESS;
	}
	log_msg(log, "Testing init forced exit (init_die)\n");
	init_die("init die test successful!");
	return DIE_RETURN;
}
