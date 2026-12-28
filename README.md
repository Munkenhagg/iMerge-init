# iMerge-init

iMerge-init is a optimized and easily expandable init system for linux

will add support for openrc init.d scripts in the future

relies preferably on builtin C99 functions tho already also supports external scripts or binaries

## Development / Usage

### Primary rules and expectations

[builtins.conf](src/builtins.conf) contains the information for all extra builtin services, in a comma separated format
therefor, you can easily strip binary size by commenting out or excluding unused services in the `builtins.conf`

builtin services should be put in their own directory inside of `src/extra`

Editable configurations should be placed in directly `/etc/imerge-init.d/` ( - Not in `/etc/imerge-init.d/init`)

Every builtin service needs a main header declaring the added function

Every builtin service must also include their own header as standard in C and `<imerge.h>`

builtin services must return `struct service_return`, optionally to avoid setting up the struct you an simply use the `<imerge-builtin.h>` header and do `return SUCCESS` or `return FAILURE("message\n")`
optionally, to immediately force-kill init in case of a fatal error you can use `init_die("message\n")` from `<imerge.h>`

if you want to print a error message but force init to continue normally, use `return SAFE_FAILURE("Message");`. doesnt have to be used just for errors, also useful for warnings or similar

to make sure the function returns right after `init_die` you should use `return DIE_RETURN;`

services should have unique names from core C / POSIX functions. it is recommended to user a `service_` prefix

services that return any useful result should have the NO_DISCARD attribute(from `<imerge-shared-defs.h>`) to ensure code correctness on common compilers. if this causes a error/warning about unused-result then you should put it under github issues

when a service doesn't return one of the macros, you must still make sure it returns .code = 0 on success

core imerge functions should not be called from builtin services without proper handling tho should generally be avoided at all costs

a builtin daemon is not supported - only external daemons are allowed

external daemons are signaled SIGTERM as a sign to stop running instead of the ordinary REQUEST_STOP for regular builtins and externals

### argument handling

all builtin services get passed core arguments simply as normal C arguments as (int action, int start, char *log)
`*log` is the log file you should primarily pass to log_msg() as the first argument in a builtin service
`start` says what caused the service to be started, the available definitions for it is in `<imerge-builtin.h>`, prefixed with `STARTED_BY_`
`action` is what to service is told to do, available definitions are in the same `<imerge-builtin.h>`, prefixed with `REQUEST_`

external services get them passed in the same order, tho log is instead defined as IMERGE_LOG_FILE, holding the path to the temporary log file for it.
for shell script programs, you can source the [sh-service-base.sh](shell/sh-service-base.sh) file to get a defined log_msg function that replicates the log_msg c functions, except it only takes the text to print as argument instead of a log pointer aswell which the C version has.
for non-shell external programs, link against the imerge-library.so/.a files generated every update, or to avoid rebuilding just every time you can simply include the /usr/lib

### Directories

- `/etc/imerge-init.d/`: most of runtime configuration for init and its services

- `/var/log/imerge-init/`: logs
