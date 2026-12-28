#ifndef IMERGE_SHARED_DEFS_H
#define IMERGE_SHARED_DEFS_H

#ifndef LOG_DIR
#define LOG_DIR "/var/log/imerge-init"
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
