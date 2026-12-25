CC = gcc
CFLAGS = -Wall -Wextra -O2
PREFIX ?= $(HOME)/.local

snappyfetch: main.c
	$(CC) $(CFLAGS) main.c -o snappyfetch
 
install: snappyfetch
	install -Dm755 snappyfetch "$(PREFIX)/bin/snappyfetch"
 
uninstall:
	rm -f "$(PREFIX)/bin/snappyfetch"
 
clean:
	rm -f snappyfetch
 
.PHONY: install uninstall clean
