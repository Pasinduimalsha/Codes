# MPI Exercise 1 – Hello World

> **Course:** HPC | 7th Semester  
> **Topic:** Introduction to MPI – Environment Management Routines

---

## Directory Structure

```
MPI/
├── mpi_hello.c          ← Basic Hello World (MPI_Init, Comm_size, Comm_rank, Get_processor_name, Finalize)
├── mpi_helloBsend.c     ← Hello World + Blocking   MPI_Send / MPI_Recv
├── mpi_helloNBsend.c    ← Hello World + Non-blocking MPI_Isend / MPI_Irecv + MPI_Wait
├── Makefile             ← Builds all targets with mpicc
├── batchscript.sh       ← SLURM batch job script (for LC cluster use)
└── README.md            ← This file
```

---

## MPI Routines Demonstrated

| Routine | Purpose |
|---|---|
| `MPI_Init` | Initialise the MPI execution environment |
| `MPI_Comm_size` | Get the **total** number of MPI tasks |
| `MPI_Comm_rank` | Get the **rank** (unique ID) of this task |
| `MPI_Get_processor_name` | Get the hostname of the processor running this task |
| `MPI_Finalize` | Terminate the MPI environment |
| `MPI_Send` / `MPI_Recv` | Blocking point-to-point communication |
| `MPI_Isend` / `MPI_Irecv` | Non-blocking point-to-point communication |
| `MPI_Wait` | Wait for a non-blocking operation to complete |

---

## Build

### On the LC cluster (or any machine with Open MPI / MVAPICH)

```bash
cd ~/mpi          # or wherever this folder lives
make              # builds:  hello  helloBsend  helloNBsend
```

To clean up binaries:

```bash
make clean
```

### Manual compile commands (as shown in the exercise)

```bash
mpicc -w -o hello       mpi_hello.c
mpicc -w -o helloBsend  mpi_helloBsend.c
mpicc -w -o helloNBsend mpi_helloNBsend.c
```

---

## Run

### Interactive on the LC cluster (SLURM `srun`)

```bash
# 8 tasks spread across 2 nodes, using the pReserved partition
srun -N2 -n8 -ppReserved ./hello

# Vary nodes and task count to observe output:
srun -N1 -n4 -ppReserved ./hello
srun -N2 -n4 -ppReserved ./hello
```

### Batch submission (SLURM)

```bash
sbatch batchscript.sh
# Monitor:
squeue -u $USER
# View output once complete:
cat hello_<JOBID>.out
```

### Local testing with Open MPI (macOS / Linux dev machine)

```bash
mpirun -np 4 ./hello
mpirun -np 4 ./helloBsend
mpirun -np 4 ./helloNBsend
```

---

## Expected Output (4 tasks, single node example)

```
Hello from task 2 / 4  running on  node1
Hello from task 0 / 4  running on  node1
Hello from task 3 / 4  running on  node1
Hello from task 1 / 4  running on  node1
MASTER: Total number of MPI tasks = 4
```

> **Note:** Lines may appear in any order — MPI tasks run concurrently and are not guaranteed to print in rank order.

---

## Key Concepts

- **Master task** is always rank `0`.
- Output order is **non-deterministic** because all tasks run in parallel.
- When you increase `-N` (nodes) or `-n` (tasks), more greeting lines appear, confirming parallelism.
- The blocking variants (`mpi_helloBsend`) make the master the aggregation point.
- The non-blocking variants (`mpi_helloNBsend`) allow overlap of communication and computation.

---

## Checking Available MPI Modules (on LC cluster)

```bash
module avail mvapich
module avail openmpi
module avail impi
module avail intel
module avail gcc
```
