#!/bin/bash
##############################################################################
# batchscript.sh  - SLURM batch submission script for MPI Exercise 1
#
# Submit with:   sbatch batchscript.sh
#
# Adjust the #SBATCH directives to match your cluster allocation.
##############################################################################

#SBATCH --job-name=mpi_hello          # Job name shown in squeue
#SBATCH --partition=pReserved         # Workshop reservation partition
#SBATCH --nodes=2                     # Request 2 nodes
#SBATCH --ntasks=8                    # Total MPI tasks across all nodes
#SBATCH --ntasks-per-node=4           # 4 tasks per node
#SBATCH --time=00:05:00               # Wall-clock limit  (hh:mm:ss)
#SBATCH --output=hello_%j.out         # stdout  (%j = job ID)
#SBATCH --error=hello_%j.err          # stderr

echo "============================================================"
echo "Job ID      : $SLURM_JOB_ID"
echo "Job name    : $SLURM_JOB_NAME"
echo "Node list   : $SLURM_JOB_NODELIST"
echo "Num nodes   : $SLURM_JOB_NUM_NODES"
echo "Num tasks   : $SLURM_NTASKS"
echo "Submit dir  : $SLURM_SUBMIT_DIR"
echo "Start time  : $(date)"
echo "============================================================"

# Optional: move to the directory where the script was submitted
cd $SLURM_SUBMIT_DIR

# ---- Run the basic Hello World ------------------------------------------
echo ""
echo ">>> Running: hello  (basic MPI environment routines)"
srun -N2 -n8 -ppReserved ./hello

# ---- Run blocking send/receive version ----------------------------------
echo ""
echo ">>> Running: helloBsend  (blocking MPI_Send / MPI_Recv)"
srun -N2 -n8 -ppReserved ./helloBsend

# ---- Run non-blocking send/receive version ------------------------------
echo ""
echo ">>> Running: helloNBsend  (non-blocking MPI_Isend / MPI_Irecv)"
srun -N2 -n8 -ppReserved ./helloNBsend

echo ""
echo "============================================================"
echo "End time: $(date)"
echo "Job complete."
echo "============================================================"
