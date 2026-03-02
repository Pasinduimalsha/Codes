# PThread routines examples
CC = clang
CFLAGS = -lpthread

init: Initialization_Routin.c
	$(CC) Initialization_Routin.c -o init $(CFLAGS)

identity: Identity_Routin.c
	$(CC) Identity_Routin.c -o identity $(CFLAGS)

pthread_once_example: pthread_once_example.c
	$(CC) pthread_once_example.c -o pthread_once_example $(CFLAGS)

all: init identity pthread_once_example

clean:
	rm -f init identity pthread_once_example

.PHONY: all clean
