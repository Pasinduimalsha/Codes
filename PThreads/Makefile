# PThreads compilation (POSIX threads - no extra install needed on macOS)

CC = clang
CFLAGS = -lpthread

hello_thread: hello_thread.c
	$(CC) hello_thread.c -o hello_thread $(CFLAGS)

calculate_square: calculate_square.c
	$(CC) calculate_square.c -o calculate_square $(CFLAGS)

thread_cancel: thread_cancel.c
	$(CC) thread_cancel.c -o thread_cancel $(CFLAGS)

thread_attr: thread_attr.c
	$(CC) thread_attr.c -o thread_attr $(CFLAGS)

multi_thread: multi_thread.c
	$(CC) multi_thread.c -o multi_thread $(CFLAGS)

thread_arg_passing: thread_arg_passing.c
	$(CC) thread_arg_passing.c -o thread_arg_passing $(CFLAGS)

thread_join: thread_join.c
	$(CC) thread_join.c -o thread_join $(CFLAGS)

thread_detached: thread_detached.c
	$(CC) thread_detached.c -o thread_detached $(CFLAGS)

thread_detach_example: thread_detach_example.c
	$(CC) thread_detach_example.c -o thread_detach_example $(CFLAGS)

join_busywork: join_busywork.c
	$(CC) join_busywork.c -o join_busywork $(CFLAGS) -lm

run: hello_thread
	./hello_thread

run-square: calculate_square
	./calculate_square

run-cancel: thread_cancel
	./thread_cancel

run-attr: thread_attr
	./thread_attr

run-multi: multi_thread
	./multi_thread

run-arg: thread_arg_passing
	./thread_arg_passing

run-join: thread_join
	./thread_join

run-detached: thread_detached
	./thread_detached

run-detach: thread_detach_example
	./thread_detach_example

run-busywork: join_busywork
	./join_busywork

clean:
	rm -f hello_thread calculate_square thread_cancel thread_attr multi_thread thread_arg_passing thread_join thread_detached thread_detach_example join_busywork

.PHONY: run run-square run-cancel run-attr run-multi run-arg run-join run-detached run-detach run-busywork clean
