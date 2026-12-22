CC ?= gcc
CFLAGS = -std=c99 -O2 -static -Wall -Wextra -pedantic-errors -Wshadow -Wconversion -Wsign-conversion -Wdouble-promotion -Wcast-qual -Wcast-align -Wpointer-arith -Wwrite-strings -Wstrict-prototypes -Wmissing-prototypes -Wmissing-declarations -Wold-style-definition -Wnested-externs -Wbad-function-cast -Wredundant-decls -Wundef -Wunused-macros -Wfloat-equal -Wformat=2 -Wswitch-enum -Wswitch-default -Wimplicit-fallthrough -Wvla -Wuninitialized -Wstrict-aliasing -Wnull-dereference -Wmissing-noreturn -Wunreachable-code -fno-omit-frame-pointer
INCLUDE = -Iinclude
SRC := devel/service_active.c init/initialize_env.c init/setup_sigchld_reap.c init/reap_children.c init/on_chld.c init/imerge_service_exited.c init/init.c communicate/finish_suspend.c communicate/decode_socket_command.c log/log_msg.c log/init_die.c log/save_log.c services/execute_service.c services/lookup_builtin_service.c generated/generated_builtin_service_table.c 
BUILTIN_SERVICE_MK = generated/service_source.mk
include $(BUILTIN_SERVICE_MK)
OBJ := $(patsubst %.c,out/%.o,$(SRC))
GEN_HEADERS = include/generated/generated_builtin_headers.h
GEN_C = generated/generated_builtin_service_table.c
BIN = out/imerge-init


all: $(BIN)

$(BUILTIN_SERVICE_MK): builtins.conf scripts/gen_builtin_service_src.sh
	mkdir -p $(dir $@)
	./scripts/gen_builtin_service_src.sh $< > $@

$(GEN_HEADERS): builtins.conf scripts/gen_builtin_headers.sh
	mkdir -p $(dir $@)
	./scripts/gen_builtin_headers.sh $< > $@

$(GEN_C): builtins.conf scripts/gen_builtin_service_table.sh
	mkdir -p $(dir $@)
	./scripts/gen_builtin_service_table.sh $< > $@


$(BIN): $(GEN_HEADERS) $(GEN_C) $(OBJ)
	$(CC) $(CFLAGS) $(INCLUDE) $(OBJ) -o $(BIN)

$(OBJ): | $(GEN_H)

out/%.o: %.c Makefile
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDE) -MMD -MP -c $< -o $@

-include $(OBJ:.o=.d)

clean:
	rm -rf out/ generated/ include/generated/
