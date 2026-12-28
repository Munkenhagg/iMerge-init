#ifndef SERVICE_HOSTNAME_H
#define SERVICE_HOSTNAME_H

#include <imerge.h>

struct service_return service_hostname(int action, int start, char *log);

#ifndef FALLBACK_HOSTNAME
#define FALLBACK_HOSTNAME "localhost"
#endif

#endif
