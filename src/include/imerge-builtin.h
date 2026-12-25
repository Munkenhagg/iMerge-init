#ifndef IMERGE_BUILTIN_H
#define IMERGE_BUILTIN_H

#include <imerge.h>

#define SUCCESS ((struct service_return){ 0, "" })
#define FAILURE(msg) (make_return(-1, (msg)))
#define DIE_RETURN ((struct service_return){ -3, "" })
#define SAFE_FAILURE(msg) (make_return(0, (msg)))

#define STARTED_BY_INIT 0
#define STARTED_BY_USERSPACE 1
#define STARTED_BY_DAEMON_EXITED 2
#define STARTED_BY_ONESHOT_CRASH 3

bool service_active(imerge_service_builtin service_function_ptr);
struct service_return make_return(int code, const char *msg);

#endif