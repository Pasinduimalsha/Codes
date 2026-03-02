# Mutex example
CC = clang
CFLAGS = -lpthread

mutex: routing.c
	$(CC) routing.c -o mutex $(CFLAGS)

run: mutex
	./mutex

clean:
	rm -f mutex

.PHONY: run clean
