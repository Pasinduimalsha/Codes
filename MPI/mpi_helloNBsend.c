#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mpi.h"

#define MASTER 0
#define TAG 99
#define BUFSIZE 256

int main(int argc, char *argv[])
{
  int numtasks, taskid, len;
  char hostname[MPI_MAX_PROCESSOR_NAME];
  int partner, message;
  MPI_Status stats[2];
  MPI_Request reqs[2];

  MPI_Init(&argc, &argv);
  MPI_Comm_rank(MPI_COMM_WORLD, &taskid);
  MPI_Comm_size(MPI_COMM_WORLD, &numtasks);

  if (numtasks % 2 != 0)
  {
    if (taskid == MASTER)
      printf("Quitting. Need an even number of tasks: numtasks=%d\n", numtasks);
  }
  else
  {
    MPI_Get_processor_name(hostname, &len);
    printf("Hello from task %d on %s!\n", taskid, hostname);
    if (taskid == MASTER)
      printf("MASTER: Number of MPI tasks is: %d\n", numtasks);

    if (taskid < numtasks / 2)
      partner = numtasks / 2 + taskid;
    else if (taskid >= numtasks / 2)
      partner = taskid - numtasks / 2;

    MPI_Irecv(&message, 1, MPI_INT, partner, 1, MPI_COMM_WORLD, &reqs[0]);
    MPI_Isend(&taskid, 1, MPI_INT, partner, 1, MPI_COMM_WORLD, &reqs[1]);

    MPI_Waitall(2, reqs, stats);
    // This is the "waiting room." The program stops here and waits until both (2) requests in the reqs array are 100% complete.

    printf("Task %d is partner with %d\n", taskid, message);
  }

  MPI_Finalize();
  return 0;
}


