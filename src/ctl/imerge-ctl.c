#include <imerge-shared-defs.h>
#include <imerge-ctl.h>
#include <imerge.h>
#include <stdio.h>
#include <stddef.h>
#include <string.h>
#include <errno.h>
#include <stdbool.h>

int main(int argc, char **argv) {
	char helpmsg[] = "iMerge-init command line utility\n\nUsage:\n\thelp: Show this help message\n\tlist-builtins: Show the builtin C services the init system was compiled with\n\tlist-enabled: List the current enabled services in the configuration file\n\tstart <service> [--external]: executes the service provided (treated as a path if --external is used)\n";
	if (argc < 2) {
		printf("Not enough arguments\n%s", helpmsg);
		return 1;
	}
	if (strcmp(argv[1], "help") == 0) {
		printf("%s", helpmsg);
	}
	if (strcmp(argv[1], "list-builtins") == 0) {
		for (size_t i = 0; builtin_service_plain_list[i].name != NULL; i++) {
			printf("%s - %s\n", builtin_service_plain_list[i].name, (builtin_service_plain_list[i].description != NULL) ? builtin_service_plain_list[i].description : "No info");
		}
		return 0;
	}
	if (strcmp(argv[1], "list-enabled") == 0) {
		int c;
		FILE *conf = fopen(CONFIG_FILEPATH, "rb");
		if (conf == NULL) {
			printf("Failed to open imerge-init configuration: %s", strerror(errno));
			return 1;
		}
		size_t s = 0;
		bool comment = false;
		char svcstring[MAX_SERVICES * MAX_PER_SERVICE];
		bool last_was_nl = true;
		svcstring[0] = '\0';
		while ((c = fgetc(conf)) != EOF) {
			if (c == '\n') {
				comment = false;
			}
			if (c == '#') {
				comment = true;
			}
			if (comment) {
				continue;
			}
			if (s + 1 < sizeof(svcstring)) {
				if (c == '\n' && last_was_nl) {
					continue;
				}
				svcstring[s] = (char)c;
				svcstring[s + 1] = '\0';
				s++;
				last_was_nl = (c == '\n');
			}
		}
		if (svcstring[0] == '\0') {
			printf("No services currently enabled!\n");
		}
		printf("%s", svcstring);
		return 0;
	}
	if (strcmp(argv[1], "clean-logs") == 0) {
		printf("Cleaning up log files");
		char s[] = "clean_logs";
		send_raw_command("start", s);
	}
	if (strcmp(argv[1], "start") == 0) {
		if (argc < 3) {
			printf("start: Not enough arguments\n");
			return 1;
		}
		char args[MAX_PER_SERVICE + 32] = "";
		size_t off = 0;
		for (int i = 2; i < argc; i++) {
			int n = snprintf(args + off, sizeof(args) - off, "%s%s", i > 2 ? " " : "", argv[i]);
			if (n < 0 || (size_t)n >= sizeof(args) - off) {
				printf("Too long arguments\n");
			}
			off += (size_t)n;
		}
		send_raw_command("start", args);
		return 0;
	}
	if (strcmp(argv[1], "stop") == 0) {
		if (argc < 3) {
			printf("stop: Not enough arguments");
			return 1;
		}
		send_raw_command("stop", argv[2]);
		return 0;
	}
	printf("Not a operation: %s\n%s", argv[1], helpmsg);
	return 1;
}
