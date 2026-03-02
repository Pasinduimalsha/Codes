# PThread routines examples
CC = clang
CFLAGS = -lpthread

init: Initialization_Routin.c
	$(CC) Initialization_Routin.c -o init $(CFLAGS)

identity: Identity_Routin.c
	$(CC) Identity_Routin.c -o identity $(CFLAGS)

all: init identity

clean:
	rm -f init identity

.PHONY: all clean
