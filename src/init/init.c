#define _POSIX_C_SOURCE 200809L
#include <imerge.h>
#include <imerge-shared-functions.h>
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stddef.h>
#include <stdlib.h>

struct die_struct die = { false, "" };
char full_log[PER_SESSION_LOG_SIZE] = "";
struct service_track_map service_tracker = { .count = 0 };

int main(void) {
	environ = initialize_env(NULL);
	FILE *config_f;
	if ((config_f = fopen(CONFIG_FILEPATH, "rb")) == NULL) {
		log_msg(UNIVERSAL_LOG, "Fatal: unable to open configuration file at %s\n", CONFIG_FILEPATH);
		handle_die();
		return 1;
	}
	struct service *service_map = calloc(MAX_SERVICES, sizeof(struct service));
	size_t lazylen = 0;
	size_t count = 0;
	for (size_t i = 0; i < MAX_SERVICES; i++) {
		memset(&service_map[count], 0, sizeof service_map[count]);
		char input[MAX_PER_SERVICE] = "";
		size_t offset = 0;
		bool valid = false;
		bool last_was_space = false;
		bool comment = false;
		int c;
		while ((c = fgetc(config_f)) != '\n' && c != EOF && lazylen < MAX_PER_SERVICE - 1) {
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

			input[lazylen] = (char)c;
			input[lazylen + 1] = '\0';
			lazylen++;
			if (!complete_section) {
				last_was_space = false;
			} else {
				last_was_space = true;
			}
			if (complete_section) {
				input[lazylen - 1] = '\0';
				char *word = input + offset;
				if (strcmp(word, "private") == 0) {
					service_map[count].private_session = true;
				} else if (strcmp(word, "daemon") == 0) {
					service_map[count].daemon = true;
				} else if (strcmp(word, "external") == 0) {
					service_map[count].external = true;
				} else {
					input[lazylen - 1] = ' ';
					continue;
				}
				lazylen = offset;
				input[lazylen] = '\0';
			}
		}
		if (service_map[count].daemon && !service_map[count].external) {
			log_msg(UNIVERSAL_LOG, "service entry %zu: %s: Cannot be non-external daemon service!!! skipping.", count, input + offset);
			valid = false;
		} else if (input[offset] != '\0') {
			#ifdef DEBUG_BUILD
			printf("token='%s'\n", input + offset);
			#endif
			if (service_map[count].external) {
				service_map[count].location.external_path = strdup(input + offset);
				service_map[count].displayname = strdup(input + offset);
			} else {
				service_map[count].location.function_ptr = lookup_builtin_service(input + offset);
				if (service_map[count].location.function_ptr != NULL) {
					service_map[count].displayname = strdup(input + offset);
				}
			}
			valid = ((service_map[count].external) ? (service_map[count].location.external_path != NULL) : service_map[count].location.function_ptr != NULL);
		}
		if (valid) {
			count++;
		} else {
			free(service_map[count].displayname);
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
		struct service_return r = execute_service(&service_map[i], REQUEST_START, STARTED_BY_INIT, UNIVERSAL_LOG);
		log_msg(UNIVERSAL_LOG, "%s\n%s: ", r.log, service_map[i].displayname);
		if (die.now) {
			log_msg(UNIVERSAL_LOG, "\033[31mFAIL\033[0m\nService called init_die(): %s", die.reason);
			for (size_t j = 0; j < MAX_SERVICES; j++) {
				release_svc_strings(&service_map[j]);
			}
			free(service_map);
			log_msg(UNIVERSAL_LOG, "\n");
			handle_die();
			return 1;
		}
		if (r.code != 0) {
			log_msg(UNIVERSAL_LOG, "\033[38;5;208mFAIL\033[0m\n");
		} else {
			log_msg(UNIVERSAL_LOG, "\033[32mGOOD\033[0m\n");
		}
	}

	finish_suspend();

	for (size_t j = 0; service_map[j].displayname != NULL; j++) {
		release_svc_strings(&service_map[j]);
	}
	free(service_map);
	handle_die();
	free(environ);
	return 1;
}
