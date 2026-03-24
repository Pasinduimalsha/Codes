#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mpi.h"

#define MASTER 0

int main(int argc, char *argv[])
{
  int numtasks, taskid, len, partner, message;
  char hostname[MPI_MAX_PROCESSOR_NAME];
  MPI_Status status;

  MPI_Init(&argc, &argv);
  MPI_Comm_size(MPI_COMM_WORLD, &numtasks);
  MPI_Comm_rank(MPI_COMM_WORLD, &taskid);

  if (numtasks % 2 != 0)
  {
    if (taskid == MASTER)
      printf("Quitting. Need an even number of tasks: numtasks=%d\n", numtasks);
    //  This is an odd and to ahve a partner for each process, need an eevent numbers
  }
  else
  {
    if (taskid == MASTER)
      printf("MASTER: Number of MPI tasks is: %d\n", numtasks);

    MPI_Get_processor_name(hostname, &len);
    printf("Hello from task %d on %s!\n", taskid, hostname);

    if (taskid < numtasks / 2)
    {
      partner = numtasks / 2 + taskid;
      MPI_Send(&taskid, 1, MPI_INT, partner, 1, MPI_COMM_WORLD);
      MPI_Recv(&message, 1, MPI_INT, partner, 1, MPI_COMM_WORLD, &status);
      // 1st one means sending 1 data element
      // 2nd one means "Id number" for the specific message
    }
    else if (taskid >= numtasks / 2)
    {
      partner = taskid - numtasks / 2;
      MPI_Recv(&message, 1, MPI_INT, partner, 1, MPI_COMM_WORLD, &status);
      MPI_Send(&taskid, 1, MPI_INT, partner, 1, MPI_COMM_WORLD);
    }

    printf("Task %d is partner with %d\n", taskid, message);
  }

  MPI_Finalize();
  return 0;
}


// Why the different order? If everyone tried to Send at the exact same time without a receiver ready, or if everyone tried to Recv while waiting for a sender, the program could "hang" (Deadlock). By flipping the order for the second group, the code ensures there is always a sender for every receiver.


