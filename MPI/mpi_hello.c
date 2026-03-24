#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <mpi.h>

#define MASTER 0
#define MAX_NAME 256

int main(int argc, char *argv[])
{
    int numtasks, taskid, namelen;
    char hostname[MAX_NAME];

    MPI_Init(&argc, &argv);
    MPI_Comm_size(MPI_COMM_WORLD, &numtasks);
    MPI_Comm_rank(MPI_COMM_WORLD, &taskid);
    MPI_Get_processor_name(hostname, &namelen);

    printf("Hello from task %d / %d running on %s\n", taskid, numtasks, hostname);

    if (taskid == MASTER)
    {
        printf("MASTER: Total number of MPI tasks = %d\n", numtasks);
    }

    MPI_Finalize();
    return EXIT_SUCCESS;
}

