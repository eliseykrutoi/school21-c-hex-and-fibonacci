CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Wpedantic -O2

PROGRAMS = 1948 char_decode quest3
BINARIES = $(addprefix build/,$(PROGRAMS))

.PHONY: all clean
all: $(BINARIES)

build/1948 build/char_decode: src/codec.h

build/%: src/%.c | build
	$(CC) $(CPPFLAGS) $(CFLAGS) $< $(LDFLAGS) $(LDLIBS) -o $@

build:
	mkdir -p $@

clean:
	$(RM) $(BINARIES)
