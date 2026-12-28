#define _POSIX_C_SOURCE 200809L
#include <imerge.h>
#include <imerge-shared-functions.h>
#include <stddef.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <stdio.h>

NO_DISCARD int decode_socket_command(char *socklog, char *cmd) {
	char arrcmd[5][1024] = {0};
	size_t field = 0;
	size_t ci = 0;
	for (size_t i = 0; cmd[i] != '\0'; i++) {
		if (cmd[i] == '\0') {
			break;
		}
		if (isspace((unsigned char)cmd[i])) {
			if (ci > 0) {
				field++;
				ci = 0;
			}
			continue;
		}
		if (field >= 3 || ci >= sizeof(arrcmd[0]) - 1) {
			log_msg(socklog, "Too many or too long arguments.\n");
			return 0;
		}
		arrcmd[field][ci++] = cmd[i];
	}
	size_t argc = field + (ci > 0);
	if (strcmp(arrcmd[0], "start") == 0) {
		if (argc < 2) {
			log_msg(socklog, "Not enough arguments passed to socket.\n");
			return 0;
		}
		struct service *svc = calloc(1, sizeof(struct service));
		svc->displayname = strdup(arrcmd[1]);
		if (argc == 3 && (strcmp(arrcmd[2], "--external") == 0 || strcmp(arrcmd[3], "--external") == 0)) {
			svc->external = true;
			svc->location.external_path = strdup(arrcmd[1]);
		} else {
			svc->external = false;
			for (size_t j = 0; service_builtin_table[j].name != NULL; j++) {
				if (strcmp(arrcmd[1], service_builtin_table[j].name) == 0) {
					svc->location.function_ptr = service_builtin_table[j].ptr;
					break;
				}
			}
			if (!svc->location.function_ptr) {
				log_msg(socklog, "Invalid name. please provide a valid builtin name, see all using imerge-ctl list-builtins. use --external after the name if it is a external path to a binary or script\n");
				release_svc_entry(svc);
				return 1;
			}
		}
		log_msg(socklog, "- START %s\n", svc->displayname);
		struct service_return ret = execute_service(svc, REQUEST_START, STARTED_BY_USERSPACE, socklog);
		log_msg(socklog, "%s", ret.log);
		if (die.now) {
			log_msg(socklog, "%s: \033[31mFAIL\033[0m\nService called init_die(): %s\n", svc->displayname, die.reason);
			release_svc_entry(svc);
			return 3;
		}
		if (ret.code != 0) {
			log_msg(socklog, "%s: \033[38;5;208mFAIL\033[0m\n", svc->displayname);
			for (size_t o = 0; o < service_tracker.count; o++) {
				if (service_tracker.services[o].service_info_link == svc) {
					service_tracker.services[o].active = false;
				}
			}
		} else {
			log_msg(socklog, "%s: \033[32mGOOD\033[0m\n", svc->displayname);
		}
		release_svc_entry(svc);

	}
	if (strcmp(arrcmd[0], "stop") == 0) {
		if (argc < 2) {
			log_msg(socklog, "Not enough arguments passed to socket");
			return 0;
		}
		struct service *svc = calloc(1, sizeof(struct service));
		svc->displayname = strdup(arrcmd[1]);
		if (argc == 3 && (strcmp(arrcmd[2], "--external") == 0 || strcmp(arrcmd[3], "--external") == 0)) {
			svc->external = true;
			svc->location.external_path = strdup(arrcmd[1]);
		} else {
			svc->external = false;
			for (size_t j = 0; service_builtin_table[j].name != NULL; j++) {
				if (strcmp(arrcmd[1], service_builtin_table[j].name) == 0) {
					svc->location.function_ptr = service_builtin_table[j].ptr;
					break;
				}
			}
			if (!svc->location.function_ptr) {
				log_msg(socklog, "Invalid name. please provide a valid builtin name, see all using imerge-ctl list-builtins. use --external after the name if it is a external path to a binary or script\n");
				release_svc_entry(svc);
				return 1;
			}
		}
		log_msg(socklog, "- STOP %s\n", svc->displayname);
		struct service_return r = execute_service(svc, REQUEST_STOP, STARTED_BY_USERSPACE, socklog);
		log_msg(socklog, "%s", r.log);
		if (die.now) {
			log_msg(socklog, "%s: \033[31mFAIL\033[0m\nService called init_die(): %s\n", svc->displayname, die.reason);
			release_svc_entry(svc);
			return -3;
		}
		release_svc_entry(svc);
	}
	return 0;
}
