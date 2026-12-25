#ifndef SERVICE_HOSTNAME_H
#define SERVICE_HOSTNAME_H

#include <imerge.h>

struct service_return service_hostname(int start);

#ifndef FALLBACK_HOSTNAME
#define FALLBACK_HOSTNAME "localhost"
#endif

#endif