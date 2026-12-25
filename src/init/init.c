#define _POSIX_C_SOURCE 200809L
#include <imerge.h>
#include <imerge-builtin.h>
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stddef.h>
#include <time.h>
#include <stdlib.h>

struct die_struct die = { false, "" };
char full_log[PER_SESSION_LOG_SIZE] = "";
struct service_track_map service_tracker = { .count = 0 };
struct service service_map[MAX_SERVICES] = { 0 };

int main(void) {
	environ = initialize_env();
	FILE *config_f;
	if ((config_f = fopen(CONFIG_FILEPATH, "rb")) == NULL) {
		log_msg(UNIVERSAL_LOG, "Fatal: unable to open configuration file at %s\n", CONFIG_FILEPATH);
		goto die;
	}
	size_t lazylen = 0;
	size_t count = 0;
	for (size_t i = 0; i < MAX_SERVICES; i++) {
		service_map[count].external = false;
		char input[MAX_PER_SERVICE] = "";
		size_t offset = 0;
		bool last_was_space = false;
		bool comment = false;
		int c;
		while ((c = fgetc(config_f)) != '\n' && c != EOF) {
			if (comment) {
				continue;
			}
			if (c == '#') {
				comment = true;
				continue;
			}
			bool complete_section = isspace((unsigned char)c);
			if (complete_section && last_was_space) {
				continue;
			}
			if (!complete_section) {
				input[lazylen] = (char)c;
				input[lazylen + 1] = '\0';
				lazylen++;
				last_was_space = false;
			} else {
				last_was_space = true;
			}
			if (strcmp(input + offset, "external") == 0 && complete_section) {
				service_map[count].external = true;
				offset += 8;
				continue;
			}
		}
		if (input[offset] != '\0') {
			#ifdef DEBUG_BUILD
			fprintf(stderr, "token='%s'\n", input + offset);
			#endif
			if (service_map[count].external) {
				size_t pathlen = strlen(input + offset) + 1;
				char *copy = malloc(pathlen);
				memcpy(copy, input + offset, pathlen);
				service_map[count].location.external_path = copy;
			} else {
				service_map[count].location.function_ptr = lookup_builtin_service(input + offset);
				size_t namelen = strlen(input + offset) + 1;
				char *copy = malloc(namelen);
				memcpy(copy, input + offset, namelen);
				service_map[count].displayname = copy;
			}
			if (service_map[count].location.function_ptr != NULL) {
				count++;
			}
		}
		lazylen = 0;
		if (c == EOF) {
			break;
		}
	}
	fclose(config_f);
	#ifdef DEBUG_BUILD
	fprintf(stderr, "count=%zu\n", count);
	#endif
	for (size_t i = 0; i < count; i++) {
		log_msg(UNIVERSAL_LOG, "- %s\n", service_map[i].displayname);
		struct service_return r = execute_service(&service_map[i], STARTED_BY_INIT);
		log_msg(UNIVERSAL_LOG, "%s\n%s: ", r.log, service_map[i].displayname);
		if (die.now) {
			log_msg(UNIVERSAL_LOG, "\033[31mFAIL\033[0m\nService called init_die(): %s", die.reason);
			for (size_t j = 0; j < MAX_SERVICES; j++) {
				if (service_map[j].external && service_map[j].location.external_path != NULL) {
					free(service_map[j].location.external_path);
				}
				free(service_map[j].displayname);
				service_map[j].displayname = NULL;
			}
			log_msg(UNIVERSAL_LOG, "\n");
			goto die;
		}
		service_tracker.services[i].service_info_link = &service_map[i];
		service_tracker.count++;
		if (r.code != 0) {
			log_msg(UNIVERSAL_LOG, "\033[38;5;208mFAIL\033[0m\n");
			service_tracker.services[i].active = false;
		} else {
			log_msg(UNIVERSAL_LOG, "\033[32mGOOD\033[0m\n");
			service_tracker.services[i].active = true;
		}
	}



	for (size_t j = 0; j < MAX_SERVICES; j++) {
		if (service_map[j].external && service_map[j].location.external_path != NULL) {
			free(service_map[j].location.external_path);
		}
		free(service_map[j].displayname);
		service_map[j].displayname = NULL;
	}
	return 1;

die: {
	struct timespec ts;
	struct tm tm;
	char stamp[32];
	char path[256];
	clock_gettime(CLOCK_REALTIME, &ts);
	localtime_r(&ts.tv_sec, &tm);
	strftime(stamp, sizeof stamp, "%Y-%m-%d_%H-%M-%S", &tm);
	snprintf(path, sizeof path, "/var/log/imerge-init/imerge-init-%s.log", stamp);

	save_log(path, UNIVERSAL_LOG);
	return 1;
}
}
