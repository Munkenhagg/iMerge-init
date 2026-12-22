#include <imerge.h>
#include <stddef.h>
#include <string.h>

imerge_service_builtin lookup_builtin_service(char *lookname) {
	for (size_t i = 0; service_builtin_table[i].name != NULL; i++) {
		if (strcmp(service_builtin_table[i].name, lookname) == 0) {
			return service_builtin_table[i].ptr;
		}
	}
	return NULL;
}