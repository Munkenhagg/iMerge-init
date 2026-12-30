#define _POSIX_C_SOURCE 200809L
#include <imerge.h>
#include <imerge-shared-functions.h>
#include <stdio.h>
#include <spawn.h>
#include <signal.h>
#include <sys/types.h>
#include <stddef.h>
#include <string.h>
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>

NO_DISCARD struct service_return execute_service(struct service *cur_service, int action, int starter, char *return_log) {
	if (cur_service->external == true) {
		if (action == REQUEST_STOP && cur_service->external && cur_service->daemon) {
			int stopcode = stop_edaemon(cur_service);
			track_stopped_service(cur_service, stopcode);
			return SUCCESS;
		}
		struct service_return returninfo = { 0, "" };
		posix_spawnattr_t spawnattrib;
		sigset_t none;
		sigset_t all;
		pid_t npid;
		char starter_char[2];
		char action_char[2];
		snprintf(starter_char, sizeof(starter_char), "%d", starter);
		snprintf(action_char, sizeof(action_char), "%d", action);
		char *argv[5];
		int n = 0;
		argv[n++] = cur_service->location.external_path;
		if (!cur_service->daemon) {
			argv[n++] = action_char;
		}
		argv[n++] = starter_char;
		argv[n] = NULL;
		char log_path[] = IMERGE_EXTERNAL_LOG_FILE;
		int fd = mkstemp(log_path);
		if (fd < 0) {
			return EXECUTE_SERVICE_FD_FAIL;
		}
		close(fd);
		char **envp = initialize_env(log_path);
		sigemptyset(&none);
		sigfillset(&all);
		posix_spawnattr_init(&spawnattrib);
		posix_spawnattr_setsigmask(&spawnattrib, &none);
		posix_spawnattr_setsigdefault(&spawnattrib, &all);
		posix_spawnattr_setpgroup(&spawnattrib, 0);
		short flags = POSIX_SPAWN_SETSIGMASK | POSIX_SPAWN_SETSIGDEF;
		if (!cur_service->private_session) {
			flags |= POSIX_SPAWN_SETPGROUP;
		}
		posix_spawnattr_setflags(&spawnattrib, flags);
		returninfo.code = posix_spawn(&npid, cur_service->location.external_path, NULL, &spawnattrib, argv, envp);
		free(envp);
		#ifdef DEBUG_BUILD
		log_msg(UNIVERSAL_LOG, "spawn %s: %s (pid %d)", cur_service->location.external_path, strerror(returninfo.code), returninfo.code ? -1 : (int)npid);
		#endif
		if (action == REQUEST_START) {
			track_service(cur_service, returninfo.code, npid);
		} else {
			if (returninfo.code != SERVICE_NOT_STOPPING) {
				for (size_t i = 0; i < service_tracker.count; i++) {
					if (strcmp(service_tracker.services[i].service_info_link->displayname, cur_service->displayname) == 0) {
						track_stopped_service(cur_service, returninfo.code);
						break;
					}
				}
			}
		}
		posix_spawnattr_destroy(&spawnattrib);
		return returninfo;
	} else {
		struct service_return returninfo = cur_service->location.function_ptr(action, starter, return_log);
		track_service(cur_service, returninfo.code, NP_BUILTIN);
		return returninfo;
	}
}
