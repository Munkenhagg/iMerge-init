#ifndef SERVICE_KMODULES_H
#define SERVICE_KMODULES_H

#include <imerge.h>

#ifndef MAX_KERNEL_MODULES
#define MAX_KERNEL_MODULES 128
#endif

#ifndef KMOD_LIST_FILE
#define KMOD_LIST_FILE "/etc/imerge-init.d/kmodules.conf"
#endif

struct service_return service_kmodules(int action, int start, char *log);

#endif
