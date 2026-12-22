#ifndef IMERGE_H
#define IMERGE_H

#include <stdbool.h>
#include <sys/types.h>

#ifndef CONFIG_FILEPATH
#define CONFIG_FILEPATH "/etc/imerge-init.d/configs/default.conf"
#endif
#ifndef MAX_PER_SERVICE
#define MAX_PER_SERVICE 256
#endif
#ifndef MAX_SERVICES
#define MAX_SERVICES 64
#endif
#ifndef PER_SESSION_LOG_SIZE
#define PER_SESSION_LOG_SIZE 16384
#endif
#ifndef LOG_DIR
#define LOG_DIR "/var/log/imerge-init"
#endif
#ifndef INIT_COMM_SOCKET_PATH
#define INIT_COMM_SOCKET_PATH "/run/imerge-init.sock"
#endif
#ifndef MAX_NUM_SERVICE_RETRIES
#define MAX_NUM_SERVICE_RETRIES 3
#endif

struct service_return {
	int code;
	char log[1024];
};

typedef struct service_return (*imerge_service_builtin)(void);

struct service {
	bool external;
	char *displayname;
	union {
		char *external_path;
		imerge_service_builtin function_ptr;
	} location;
};

struct imerge_builtin_service_table {
	const char *name;
	imerge_service_builtin ptr;
};

struct die_struct {
	bool now;
	const char *reason;
};

struct service_track {
	pid_t pid;
	struct service *service_info_link;
	size_t restart_tries;
	bool daemon;
	bool active;
};

struct service_track_map {
	struct service_track services[MAX_SERVICES];
	size_t count;
};

#define UNIVERSAL_LOG (full_log)

struct service_return execute_service(struct service *cur_service);
imerge_service_builtin lookup_builtin_service(char *lookname);
char **initialize_env(void);
void log_msg(char *var, const char *log);
void init_die(const char *msg);
int save_log(const char *filepath, char *log);
void finish_suspend(void);
void decode_socket_command(char *cmd);

void imerge_external_service_exited(pid_t pid, int status);
void on_chld(int sig);
void setup_sigchld_reap(void);
void reap_children(void);

extern char **environ;

extern const struct imerge_builtin_service_table service_builtin_table[];
extern struct die_struct die;
extern char full_log[PER_SESSION_LOG_SIZE];
extern int socket_pipe[2];
extern struct service_track_map service_tracker;

#include <generated/generated_builtin_headers.h>

#endif
