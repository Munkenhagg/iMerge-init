# iMerge-init

iMerge-init is a optimized and easily expandable init system for linux

will add support for openrc init.d scripts in the future

relies preferabbly on builtin C99 functions tho already also supports external scripts or binaries

## Development / Usage

builtins.conf contains the information for all extra builtin services, in a comma seperated format

builtin services should be put in their own directory inside of src/extra

Every builtin service needs a main header declaring the added function

Every builtin service must also include their own header as standard in C and `<imerge.h>`

builtin services must return `struct service_return`, optionally to avoid setting up the struct you an simply use the `<imerge-builtin.h>` header and do `return SUCCESS` or `return FAILURE("message\n")`
optionally, to immedietly force-kill init in case of a fatal error you can use `init_die("message\n")` from `<imerge.h>`

### Directories

- `/etc/imerge-init.d/configs/`: runtime configurations for what services to run, in order. default is default.conf

- `/var/log/imerge-init/`; logs

