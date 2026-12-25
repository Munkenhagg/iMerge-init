CC ?= gcc
CFLAGS = -std=c99 -O2 -Wall -Wextra -pedantic-errors -Wshadow -Wconversion -Wsign-conversion -Wdouble-promotion -Wcast-qual -Wcast-align -Wpointer-arith -Wwrite-strings -Wstrict-prototypes -Wmissing-prototypes -Wmissing-declarations -Wold-style-definition -Wnested-externs -Wbad-function-cast -Wredundant-decls -Wundef -Wunused-macros -Wfloat-equal -Wformat=2 -Wswitch-enum -Wswitch-default -Wimplicit-fallthrough -Wvla -Wuninitialized -Wstrict-aliasing -Wnull-dereference -Wmissing-noreturn -Wunreachable-code -fno-omit-frame-pointer -fsanitize=address,undefined
INCLUDE = -Iinclude
INIT_SRC := devel/service_active.c devel/make_return.c init/initialize_env.c init/setup_sigchld_reap.c init/reap_children.c init/on_chld.c init/imerge_service_exited.c init/init.c communicate/finish_suspend.c communicate/decode_socket_command.c log/log_msg.c log/init_die.c log/save_log.c services/execute_service.c services/lookup_builtin_service.c generated/generated_builtin_service_table.c
CTL_SRC := ctl/send_raw_command.c ctl/imerge-ctl.c generated/generated_plain_service_list.c
BUILTIN_SERVICE_MK = generated/service_source.mk
ifneq ($(MAKECMDGOALS),clean)
	include $(BUILTIN_SERVICE_MK)
endif
INIT_OBJ := $(patsubst %.c,out/%.o,$(INIT_SRC))
CTL_OBJ := $(patsubst %.c,out/%.o,$(CTL_SRC))
OBJ := $(INIT_OBJ) $(CTL_OBJ)
GEN_HEADERS = include/generated/generated_builtin_headers.h
GEN_C = generated/generated_builtin_service_table.c
GEN_PLAIN_CTL = generated/generated_plain_service_list.c
INIT_BIN = out/imerge-init
CTL_BIN = out/imerge-ctl
BIN = $(INIT_BIN) $(CTL_BIN)
PROPS = $(addprefix /etc/imerge-init.d/,init/default.conf kmodules.conf)

all: $(BIN)

$(BUILTIN_SERVICE_MK): builtins.conf scripts/gen_builtin_service_src.sh
	@mkdir -p $(dir $@)
	@echo "GEN     $@"
	@./scripts/gen_builtin_service_src.sh $< > $@

$(GEN_HEADERS): builtins.conf scripts/gen_builtin_headers.sh
	@mkdir -p $(dir $@)
	@echo "GEN     $@"
	@./scripts/gen_builtin_headers.sh $< > $@

$(GEN_C): builtins.conf scripts/gen_builtin_service_table.sh
	@mkdir -p "$(dir $@)"
	@echo "GEN     $@"
	@./scripts/gen_builtin_service_table.sh $< > $@

$(GEN_PLAIN_CTL): builtins.conf scripts/gen_builtin_list.sh
	@mkdir -p "$(dir $@)"
	@echo "GEN     $@"
	@./scripts/gen_builtin_list.sh $< > $@

$(INIT_BIN): $(GEN_HEADERS) $(GEN_C) $(INIT_OBJ)
	@echo "CC      $@"
	@$(CC) $(CFLAGS) $(INCLUDE) $(INIT_OBJ) -o $@

$(CTL_BIN): $(GEN_PLAIN_CTL) $(CTL_OBJ)
	@echo "CC      $@"
	@$(CC) $(CFLAGS) $(INCLUDE) $(CTL_OBJ) -o $@

$(OBJ): | $(GEN_HEADERS)

/etc/imerge-init.d/%: props/% | setup_etc
	@echo "COPY    $@"
	@install -Dm644 "$<" "$@"

out/%.o: %.c Makefile
	@mkdir -p $(dir $@)
	@echo "CC      $@"
	@$(CC) $(CFLAGS) $(INCLUDE) -MMD -MP -c $< -o $@

-include $(OBJ:.o=.d)

setup_etc:
	@./scripts/setup_etc.sh

install_props: $(PROPS)

clean:
	@rm -rf out/ generated/ include/generated/

.PHONY: setup_etc install_props clean
