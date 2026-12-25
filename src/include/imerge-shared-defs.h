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
#endif

#if defined(__GNUC__)
#define NORETURN __attribute__((__noreturn__))
#elif defined(__STDC_VERSION__) && __STDC_VERSION__ >= 201112L
#define NORETURN _Noreturn
#else
#define NORETURN
#endif
