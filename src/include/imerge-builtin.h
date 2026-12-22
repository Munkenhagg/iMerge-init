#ifndef IMERGE_BUILTIN_H
#define IMERGE_BUILTIN_H

#include <imerge.h>

#define SUCCESS ((struct service_return){ 0, "" })
#define FAILURE(msg) ((struct service_return){ -1, msg })
#define DIE_RETURN ((struct service_return){ -3, "" })

bool service_active(imerge_service_builtin service_function_ptr);

#endif