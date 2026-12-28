#include <imerge.h>
#include <stdlib.h>

void release_svc_strings(struct service *svc) {
	if (svc->external) {
		free(svc->location.external_path);
	}
	free(svc->displayname);
}
