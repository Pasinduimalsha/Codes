##############################################################################
# Makefile for MPI Exercise 1 - Hello World programs
#
# USAGE
#   make           - build all MPI targets
#   make clean     - remove compiled binaries
#
# The MPI compiler wrappers (mpicc, mpif77, mpif90) automatically link the
# correct MPI library. The -w flag suppresses compiler warnings so output
# is cleaner during learning exercises.
##############################################################################

CC      = mpicc
CFLAGS  = -w -O2

# All MPI C targets
TARGETS = hello helloBsend helloNBsend

.PHONY: all clean

all: $(TARGETS)

# ---- Hello World (basic MPI environment routines) ------------------------
hello: mpi_hello.c
	$(CC) $(CFLAGS) -o $@ $<
	@echo "Built: $@"

# ---- Hello World - Blocking send/receive ---------------------------------
helloBsend: mpi_helloBsend.c
	$(CC) $(CFLAGS) -o $@ $<
	@echo "Built: $@"

# ---- Hello World - Non-blocking send/receive -----------------------------
helloNBsend: mpi_helloNBsend.c
	$(CC) $(CFLAGS) -o $@ $<
	@echo "Built: $@"

# ---- Remove compiled binaries -------------------------------------------
clean:
	rm -f $(TARGETS)
	@echo "Cleaned."
