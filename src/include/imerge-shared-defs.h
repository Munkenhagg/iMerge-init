#ifndef IMERGE_SHARED_DEFS_H
#define IMERGE_SHARED_DEFS_H

#ifndef LOG_DIR
#define LOG_DIR "/var/log/imerge-init"
#endif
#ifndef LOG_GLOB
#define LOG_GLOB "/imerge-init-*.log"
#endif
#ifndef INIT_COMM_SOCKET_PATH
#define INIT_COMM_SOCKET_PATH "/run/imerge-init.sock"
#endif
#ifndef CONFIG_FILEPATH
#define CONFIG_FILEPATH "/etc/imerge-init.d/init/default.conf"
#endif
#ifndef MAX_PER_SERVICE
#define MAX_PER_SERVICE 256
#endif
#ifndef MAX_SERVICES
#define MAX_SERVICES 64
#endif
#ifndef TIMER_LATENCY_MS
#define TIMER_LATENCY_MS 10
#endif

#define DEPEND(name) (await_service(name))

#define SUCCESS ((struct service_return){ 0, "" })
#define FAILURE(msg) (make_return(1, (msg)))
#define DIE_RETURN ((struct service_return){ 3, "" })
#define SAFE_FAILURE(msg) (make_return(0, (msg)))

#define SERVICE_NOT_STOPPING 2

#define STARTED_BY_INIT 0
#define STARTED_BY_USERSPACE 1
#define STARTED_BY_DAEMON_EXITED 2
#define STARTED_BY_ONESHOT_CRASH 3

#define REQUEST_START 0
#define REQUEST_STOP 1

#define EXECUTE_SERVICE_FD_FAIL ((struct service_return){ 4, "execute_service external temp log file creation failed" })

#if defined(__GNUC__)
#define NORETURN __attribute__((__noreturn__))
#elif defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
#define NORETURN _Noreturn
#else
#define NORETURN
#endif
#if defined(__GNUC__) && (__GNUC__ > 3 || (__GNUC__ == 3 && __GNUC_MINOR__ >= 4))
#define NO_DISCARD __attribute__((warn_unused_result))
#elif defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L
#define NO_DISCARD [[nodiscard]]
#else
#define NO_DISCARD
#endif

#endif
