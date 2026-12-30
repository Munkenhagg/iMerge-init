#ifndef SERVICE_REMOUNT_RW_ROOT
#define SERVICE_REMOUNT_RW_ROOT

#include <imerge.h>

struct service_return service_remount_rw_root(int action, int start, char *log);

#endif
