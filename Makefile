CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -O0 -g -D_POSIX_C_SOURCE=200809L

.PHONY: all clean
all: parseseed

syntax.tab.c syntax.tab.h: syntax.y node.h
	bison -d -o syntax.tab.c syntax.y

lexical.yy.c: lexical.l syntax.tab.h
	flex -o lexical.yy.c lexical.l

parseseed: main.c node.c node.h syntax.tab.c syntax.tab.h lexical.yy.c
	$(CC) $(CFLAGS) -o $@ main.c node.c syntax.tab.c lexical.yy.c

clean:
	rm -f parseseed syntax.tab.c syntax.tab.h lexical.yy.c
