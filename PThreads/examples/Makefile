# PThreads examples - commented versions
CC = clang
CFLAGS = -lpthread -lm

join_busy: join_busy_example.c
	$(CC) join_busy_example.c -o join_busy $(CFLAGS)

passing_arg: passing_argument_example.c
	$(CC) passing_argument_example.c -o passing_arg $(CFLAGS)

create_terminate: create_and_terminate_example.c
	$(CC) create_and_terminate_example.c -o create_terminate $(CFLAGS)

all: join_busy passing_arg create_terminate

clean:
	rm -f join_busy passing_arg create_terminate

.PHONY: all clean
