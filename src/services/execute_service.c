#define _POSIX_C_SOURCE 200890L
#include <imerge.h>
#include <imerge-builtin.h>
#include <stdio.h>
#include <spawn.h>
#include <signal.h>
#include <sys/types.h>
#include <stddef.h>

struct service_return execute_service(struct service *cur_service, int starter) {
	if (cur_service->external == true) {
		FILE *service_binary;
		struct service_return returninfo = { 0, "" };
		if ((service_binary = fopen(cur_service->location.external_path, "rb")) == NULL) {
			log_msg(returninfo.log, "External service not found or inaccessible:");
			log_msg(returninfo.log, (const char*)cur_service->location.external_path);
			log_msg(returninfo.log, "\n");
			returninfo.code = -131;
			return returninfo;
		}
		fclose(service_binary);
		posix_spawnattr_t spawnattrib;
		sigset_t none;
		sigset_t all;
		pid_t npid;
		char starter_char[2];
		snprintf(starter_char, sizeof(starter_char), "%d", starter);
		char *argv[] = { (char *)cur_service->location.external_path, starter_char };
		sigemptyset(&none);
		sigfillset(&all);
		posix_spawnattr_init(&spawnattrib);
		posix_spawnattr_setsigmask(&spawnattrib, &none);
		posix_spawnattr_setsigdefault(&spawnattrib, &all);
		posix_spawnattr_setpgroup(&spawnattrib, 0);
		posix_spawnattr_setflags(&spawnattrib, POSIX_SPAWN_SETSIGMASK | POSIX_SPAWN_SETSIGDEF | POSIX_SPAWN_SETPGROUP);
		returninfo.code = posix_spawn(&npid, cur_service->location.external_path, NULL, &spawnattrib, argv, environ);
		posix_spawnattr_destroy(&spawnattrib);
		return returninfo;
	} else {
		return cur_service->location.function_ptr(starter);
	}
}
