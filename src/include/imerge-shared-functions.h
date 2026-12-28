#ifndef IMERGE_SHARED_FUNCTIONS_H
#define IMERGE_SHARED_FUNCTIONS_H

#include <imerge.h>
#include <stdbool.h>

bool service_active(char *name);
struct service_return make_return(int code, const char *msg);
void init_die(const char *msg);
void log_msg(char *var, const char *frmt, ...);
int await_service(char *name);

#endif
