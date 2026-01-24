CC = gcc
CFLAGS = -Wall -std=c99
LDFLAGS = -lncurses

PREFIX ?= /usr/local
PATTERNSDIR = $(PREFIX)/share/cgol/patterns
DESTDIR ?=

all: cgol

cgol: cgol.c point.o grid.o
	$(CC) $(CFLAGS) -o $@ cgol.c point.o grid.o $(LDFLAGS)

point.o: point.h point.c
	$(CC) $(CFLAGS) -c point.c

grid.o: grid.h grid.c
	$(CC) $(CFLAGS) -DPATTERNS_DIR=\"$(PATTERNSDIR)\" -c grid.c

test: test.c point.o grid.o
	$(CC) $(CFLAGS) -o $@ test.c point.o grid.o $(LDFLAGS)

clean:
	rm -f cgol test point.o grid.o

install: cgol
	mkdir -p "$(DESTDIR)$(PREFIX)/bin"
	install -m 0755 cgol "$(DESTDIR)$(PREFIX)/bin"
	mkdir -p "$(DESTDIR)$(PATTERNSDIR)"
	cp -r patterns/* "$(DESTDIR)$(PATTERNSDIR)"

uninstall:
	rm -f "$(PREFIX)/bin/cgol"
	rm -rf "$(PREFIX)/share/cgol"

.PHONY: all clean install uninstall
