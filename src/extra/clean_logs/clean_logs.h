#ifndef CLEAN_LOGS_H
#define CLEAN_LOGS_H

#include <imerge.h>

struct service_return service_clean_logs(int action, int start, char *log);

#define KEEP_LOGS 3

#endif
