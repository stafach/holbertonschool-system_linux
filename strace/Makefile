CC = gcc
CFLAGS = -Wall -Werror -Wextra -pedantic

.PHONY: all clean

all: strace_0

strace_0: strace_0.c strace.h
	$(CC) $(CFLAGS) strace_0.c -o strace_0

clean:
	rm -f strace_0
