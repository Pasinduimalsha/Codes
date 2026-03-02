# Condition variable examples
CC = clang
CFLAGS = -lpthread

cond_init: cond_init_destroy.c
	$(CC) cond_init_destroy.c -o cond_init $(CFLAGS)

cond_attr: cond_attr_example.c
	$(CC) cond_attr_example.c -o cond_attr $(CFLAGS)

cond_wait: cond_wait_signal.c
	$(CC) cond_wait_signal.c -o cond_wait $(CFLAGS)

all: cond_init cond_attr cond_wait

clean:
	rm -f cond_init cond_attr cond_wait

.PHONY: all clean
