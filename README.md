# iMerge-init

iMerge-init is a optimized and easily expandable init system for linux

will add support for openrc init.d scripts in the future

relies preferabbly on builtin C99 functions tho already also supports external scripts or binaries

## Development / Usage

[builtins.conf](src/builtins.conf) contains the information for all extra builtin services, in a comma seperated format
therefor, you can easily strip binary size by commenting out or excluding unused services in the `builtins.conf`

builtin services should be put in their own directory inside of `src/extra`

Editable configurations should be placed in directly `/etc/imerge-init.d/` ( - Not in `/etc/imerge-init.d/init`)

Every builtin service needs a main header declaring the added function

Every builtin service must also include their own header as standard in C and `<imerge.h>`

builtin services must return `struct service_return`, optionally to avoid setting up the struct you an simply use the `<imerge-builtin.h>` header and do `return SUCCESS` or `return FAILURE("message\n")`
optionally, to immedietly force-kill init in case of a fatal error you can use `init_die("message\n")` from `<imerge.h>`

to make sure the function reutrns right after `init_die` you should use `return DIE_RETURN;`

services should have unique names from core C / POSIX functions. it is recommended to user a `service_` prefix

### Directories

- `/etc/imerge-init.d/init`: runtime configurations for what services to run, in order. default is default.conf

- `/etc/imerge-init`

- `/var/log/imerge-init/`: logs
