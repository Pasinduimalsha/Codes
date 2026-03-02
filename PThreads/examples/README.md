# PThread Examples - Overview

## Mutex (`Mutex/`)

**routing.c** – Mutex for protecting shared data
- **Problem:** Two threads increment `shared_counter` 10,000 times each. Without protection, the result is often < 20,000 (race condition).
- **Solution:** `pthread_mutex_lock` / `pthread_mutex_unlock` around the critical section.
- **Flow:** init mutex → create threads → each thread locks, increments, unlocks → join → destroy mutex.

---

## Routines (`Routin/`)

**Initialization_Routin.c** – `pthread_once`
- Runs a function exactly once, even if many threads call it.
- First thread executes the init; others wait and then continue.
- Use for: one-time setup (open file, init library, allocate shared data).

**Identity_Routin.c** – `pthread_self` and `pthread_equal`
- Each thread gets its ID with `pthread_self()`.
- Compare IDs with `pthread_equal(id1, id2)` to detect “am I the main thread?”.

---

## Stack Size (`Stack_sieze/`)

**custome_stack_size.c** – Custom stack size
- Default thread stack is often 512 KB–8 MB.
- Use `pthread_attr_setstacksize()` when threads need large locals (big arrays, deep recursion).
- Example: 5M-int array (~20 MB) needs a larger stack.

**manual_stack_size.c** – Manually allocated stack
- Allocate stack with `malloc`, then `pthread_attr_setstack()`.
- Use when you need full control over stack placement.

---

## Core Examples (root of `examples/`)

**join_busy_example.c** – `pthread_join` and status
- Create joinable threads, wait with `pthread_join`, get exit value via `pthread_exit`.

**passing_argument_example.c** – Passing arguments
- Use an array of IDs and pass `taskids[i]` (value), not `&i`, to avoid races.

**create_and_terminate_example.c** – `pthread_cancel`
- Create a thread, let it run, then cancel it with `pthread_cancel`.
- Must still `pthread_join` after cancel. Check `PTHREAD_CANCELED`.

---

## Build

```bash
# Mutex
cd Mutex && make mutex && ./mutex

# Routines
cd Routin && make all && ./init && ./identity

# Stack size
cd Stack_sieze && make all && ./manual && ./custom

# Core examples
make join_busy passing_arg create_terminate
```
