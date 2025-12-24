all: cgol

cgol: cgol.c point.o grid.o
	gcc -Wall -o cgol cgol.c point.o grid.o -lncurses

point.o: point.h point.c
	gcc -Wall -o point.o -c point.c

grid.o: grid.h grid.c
	gcc -Wall -o grid.o -c grid.c

clean: cgol
	rm -f cgol point.o grid.o

install: cgol
	mkdir -p /usr/local/bin
	install -m 0755 cgol /usr/local/bin

uninstall:
	rm -f /usr/local/bin/cgol

.PHONY: all clean install uninstall
