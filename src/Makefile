CC ?= gcc
STRIP = strip
CFLAGS = -std=c99 -O2 -fPIC -Wall -Wextra -pedantic-errors -Wshadow -Wconversion -Wsign-conversion -Wdouble-promotion -Wcast-qual -Wcast-align -Wpointer-arith -Wwrite-strings -Wstrict-prototypes -Wmissing-prototypes -Wmissing-declarations -Wold-style-definition -Wnested-externs -Wbad-function-cast -Wredundant-decls -Wundef -Wunused-macros -Wfloat-equal -Wformat=2 -Wswitch-enum -Wswitch-default -Wimplicit-fallthrough -Wvla -Wuninitialized -Wstrict-aliasing -Wnull-dereference -Wmissing-noreturn -Wunreachable-code -fno-omit-frame-pointer -Werror=unused-result
STRIPFLAGS = --strip-all --remove-section=.comment --remove-section=.note --remove-section=.note.gnu.build-id --remove-section=.note.ABI-tag
INCLUDE = -Iinclude
INIT_SRC := devel/service_active.c devel/make_return.c devel/await_service.c devel/release_svc_entry.c devel/release_svc_strings.c init/initialize_env.c init/setup_sigchld_reap.c init/reap_children.c init/on_chld.c init/imerge_service_exited.c init/init.c communicate/finish_suspend.c communicate/decode_socket_command.c log/log_msg.c log/init_die.c log/save_log.c services/execute_service.c services/track_service.c services/track_stopped_service.c services/stop_edaemon.c services/lookup_builtin_service.c generated/generated_builtin_service_table.c init/handle_die.c
CTL_SRC := ctl/send_raw_command.c ctl/imerge-ctl.c generated/generated_plain_service_list.c
BUILTIN_SERVICE_MK = generated/service_source.mk
ifeq ($(filter clean uninstall,$(MAKECMDGOALS)),)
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
LIBDIR = /usr/local/lib64
BINDIR = /usr/local/bin
HEADERDIR = /usr/local/include/imerge
LIBSO = out/libimerge.so
LIBA = out/libimerge.a
VER = 1.0.1
VERMAJOR = 1
LIB_SRC = log/log_msg.c log/init_die.c devel/make_return.c devel/service_active.c devel/await_service.c
LIB_OBJ = $(patsubst %.c,out/%.o,$(LIB_SRC))
HEADERS = imerge-shared-defs.h imerge-shared-functions.h

all: $(BIN) $(LIBSO) $(LIBA) externals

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
	@$(CC) $(CFLAGS) -static $(INCLUDE) $(INIT_OBJ) -o $@
	@echo "STRIP   $@"
	@$(STRIP) $(STRIPFLAGS) $@

$(CTL_BIN): $(GEN_PLAIN_CTL) $(CTL_OBJ)
	@echo "CC      $@"
	@$(CC) $(CFLAGS) -static $(INCLUDE) $(CTL_OBJ) -o $@
	@echo "STRIP   $@"
	@$(STRIP) $(STRIPFLAGS) $@

$(LIBSO).$(VER): $(LIB_OBJ)
	@echo "CC      $@"
	@$(CC) $(CFLAGS) $(INCLUDE) -shared -Wl,-soname,$(LIBSO).$(VERMAJOR) $(LIB_OBJ) -o $@

$(LIBA).$(VER): $(LIB_OBJ)
	@echo "AR      $@"
	@ar rcs $@ $(LIB_OBJ)

$(LIBSO): $(LIBSO).$(VER)

$(LIBA): $(LIBA).$(VER)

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

externals: $(LIBA)
	@$(MAKE) VER=$(VER) LIBA=../$(LIBA) -C external_core

install_externals: externals
	@$(MAKE) install -C external_core

install_core: $(INIT_BIN) $(CTL_BIN)
	@echo "COPY    $^"
	@install -Dm755 -t $(BINDIR) $^

install_props: $(PROPS)

install_libs: $(LIBSO) $(LIBA)
	@echo "COPY    $^"
	@install -Dm644 -t $(LIBDIR) $(LIBA).$(VER) $(LIBSO).$(VER)
	@echo "SYM     $(LIBSO)"
	@ln -sf $(LIBDIR)/$(notdir $(LIBSO).$(VER)) $(LIBDIR)/$(notdir $(LIBSO).$(VERMAJOR))
	@ln -sf $(LIBDIR)/$(notdir $(LIBSO).$(VERMAJOR)) $(LIBDIR)/$(notdir $(LIBSO))
	@echo "SYM     $(LIBA)"
	@ln -sf $(LIBDIR)/$(notdir $(LIBA).$(VER)) $(LIBDIR)/$(notdir $(LIBA))

install_headers:
	@echo "COPY    $(HEADERS)"
	@install -Dm644 -t $(HEADERDIR) $(addprefix include/, $(HEADERS))

install: $(BIN) $(LIBSO) $(LIBA) setup_etc install_core install_libs install_headers install_externals install_props

uninstall:
	@rm -f $(LIBDIR)/$(notdir $(LIBSO).$(VER))
	@rm -f $(LIBDIR)/$(notdir $(LIBSO).$(VERMAJOR))
	@rm -f $(LIBDIR)/$(notdir $(LIBSO))
	@rm -f $(LIBDIR)/$(notdir $(LIBA).$(VER))
	@rm -f $(LIBDIR)/$(notdir $(LIBA).$(VERMAJOR))
	@rm -f $(LIBDIR)/$(notdir $(LIBA))
	@rm -f $(BINDIR)/$(notdir $(INIT_BIN))
	@rm -f $(BINDIR)/$(notdir $(CTL_BIN))
	@rm -f $(addprefix $(HEADERDIR/), $(HEADERS))
	@$(MAKE) uninstall -C external_core

clean:
	@rm -rf $(wildcard out/*) generated/ include/generated/

.PHONY: setup_etc install install_core install_props install_libs install_headers externals install_externals clean uninstall
