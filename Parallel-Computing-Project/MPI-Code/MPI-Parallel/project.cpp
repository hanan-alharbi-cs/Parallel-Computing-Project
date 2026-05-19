#define _CRT_SECURE_NO_WARNINGS 
#include <iostream>
#include <stdio.h>
#include "mpi.h"

int main()
{
    // Variables for input, calculations and MPI info
    long long n;
    long long local_sum = 0;
    long long total_sum = 0;
    int rank, size;
    double start, finish;

    // Initialize MPI environment and get rank and size
    MPI_Init(NULL,NULL);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // Process 0 asks the user for the input value
    if (rank == 0) {
        printf("Enter value of n: ");
        fflush(stdout);
        scanf("%lld", &n);
    }

    // Send the value of n to all other processes
    MPI_Bcast(&n, 1, MPI_LONG_LONG, 0, MPI_COMM_WORLD);

    // Start measuring execution time
    start = MPI_Wtime();

    // Cyclic Data Distribution: each process calculates part of the sequence
    for (long long i = rank + 1; i <= n; i += size) {
        local_sum += (i * i);
    }

    // Collect all local sums into the total_sum in process 0
    MPI_Reduce(&local_sum, &total_sum, 1, MPI_LONG_LONG, MPI_SUM, 0, MPI_COMM_WORLD);

    // Stop measuring execution time
    finish = MPI_Wtime();

    // Only process 0 prints the final results
    if (rank == 0) {
        printf("\n--- Result ---\n");
        printf("Square Pyramidal Number up to %lld is: %lld\n", n, total_sum);
        printf("Elapsed time with %d processes: %f seconds\n", size, finish - start);
        printf("--------------\n");
    }

    // Terminate MPI environment
    MPI_Finalize();
    return 0;
}