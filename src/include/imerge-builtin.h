#ifndef IMERGE_BUILTIN_H
#define IMERGE_BUILTIN_H

#define SUCCESS ((struct service_return){ 0, "" })
#define FAILURE(msg) ((struct service_return){ -1, msg })

#endif