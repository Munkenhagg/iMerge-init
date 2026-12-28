#ifndef IMERGE_BUILTIN_H
#define IMERGE_BUILTIN_H

#include <imerge.h>
#include <imerge-shared-functions.h>

#define SUCCESS ((struct service_return){ 0, "" })
#define FAILURE(msg) (make_return(1, (msg)))
#define DIE_RETURN ((struct service_return){ 3, "" })
#define SAFE_FAILURE(msg) (make_return(0, (msg)))

#define SERVICE_NOT_STOPPING 2

#define STARTED_BY_INIT 0
#define STARTED_BY_USERSPACE 1
#define STARTED_BY_DAEMON_EXITED 2
#define STARTED_BY_ONESHOT_CRASH 3

#define REQUEST_START 0
#define REQUEST_STOP 1

#define EXECUTE_SERVICE_FD_FAIL ((struct service_return){ 4, "execute_service external temp log file creation failed" })

#endif
