#include <imerge-builtin.h>
#include <imerge.h>
#include <stdio.h>

struct service_return make_return(int code, const char *msg) {
	struct service_return r = { .code = code };
	snprintf(r.log, sizeof(r.log), "%s", msg);
	return r;
}
