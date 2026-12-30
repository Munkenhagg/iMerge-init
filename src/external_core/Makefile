CC = gcc
OUT := $(patsubst %.c,../out/externals/%,$(wildcard *.c))
INCLUDE = -I../include
LIBEXECDIR = /usr/local/libexec/imerge-init

all: $(OUT)

../out/externals/%: %.c
	@echo "CC      $@"
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) $(INCLUDE) $< $(LIBA).$(VER) -o $@

install: $(OUT)
	@install -Dm755 -t $(LIBEXECDIR) $(OUT)

uninstall:
	@rm -rf $(LIBEXECDIR)

.PHONY: install
