#ifndef IMERGE_H
#define IMERGE_H

#include <stdbool.h>
#include <sys/types.h>
#include <imerge-shared-defs.h>

#ifndef PER_SESSION_LOG_SIZE
#define PER_SESSION_LOG_SIZE 16384
#endif
#ifndef MAX_NUM_SERVICE_RETRIES
#define MAX_NUM_SERVICE_RETRIES 3
#endif
#ifndef NP_BUILTIN
#define NP_BUILTIN 0
#endif
#ifndef IMERGE_EXTERNAL_LOG_FILE
#define IMERGE_EXTERNAL_LOG_FILE "/run/imerge-init-svc-log.XXXXXX"
#endif

struct service_return {
	int code;
	char log[1024];
};

typedef struct service_return (*imerge_service_builtin)(int, int, char*);

struct service {
	bool external;
	bool daemon;
	bool private_session;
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
	bool active;
};

struct service_track_map {
	struct service_track services[MAX_SERVICES];
	size_t count;
};
struct plain_builtin_description {
	const char *name;
	const char *description;
};

#define UNIVERSAL_LOG (full_log)

NO_DISCARD struct service_return execute_service(struct service *cur_service, int action, int starter, char *return_log);
imerge_service_builtin lookup_builtin_service(char *lookname);
char **initialize_env(char *log_file);
int save_log(const char *filepath, char *log);
void finish_suspend(void);
NO_DISCARD int decode_socket_command(char *socklog, char *cmd);
void handle_die(void);
void release_svc_entry(struct service *svc);
void track_service(struct service *svc, int code, pid_t npid);
void release_svc_strings(struct service *svc);
void track_stopped_service(struct service *svc, int code);
int stop_edaemon(struct service *svc);

void imerge_external_service_exited(pid_t spid, int status);
void on_chld(int sig);
void setup_sigchld_reap(void);
void reap_children(void);

extern char **environ;

extern const struct imerge_builtin_service_table service_builtin_table[];
extern struct die_struct die;
extern char full_log[PER_SESSION_LOG_SIZE];
extern int socket_pipe[2];
extern struct service_track_map service_tracker;
extern struct plain_builtin_description builtin_service_plain_list[];

#endif
