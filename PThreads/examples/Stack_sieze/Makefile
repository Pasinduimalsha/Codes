# Stack size examples
CC = clang
CFLAGS = -lpthread

manual: manual_stack_size.c
	$(CC) manual_stack_size.c -o manual $(CFLAGS)

custom: custome_stack_size.c
	$(CC) custome_stack_size.c -o custom $(CFLAGS)

all: manual custom

clean:
	rm -f manual custom

.PHONY: all clean
