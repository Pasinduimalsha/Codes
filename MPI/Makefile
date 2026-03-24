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
TARGETS = hello helloBsend helloNBsend array ser_array mm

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

# ---- Array Assignment - Data Decomposition -------------------------------
array: mpi_array.c
	$(CC) $(CFLAGS) -o $@ $<
	@echo "Built: $@"

# ---- Serial Version of Array Assignment ---------------------------------
ser_array: ser_array.c
	$(CC) $(CFLAGS) -o $@ $<
	@echo "Built: $@"

# ---- Matrix Multiplication - Master/Worker ------------------------------
mm: mpi_mm.c
	$(CC) $(CFLAGS) -o $@ $<
	@echo "Built: $@"

# ---- Remove compiled binaries -------------------------------------------
clean:
	rm -f $(TARGETS)
	@echo "Cleaned."



