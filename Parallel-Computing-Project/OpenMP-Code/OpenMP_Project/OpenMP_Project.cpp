#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <omp.h>

// Program to calculate Square Pyramidal Number using OpenMP

int main() {

    long long n;

    long long result = 0;

    int thread_count;

    double start_time, end_time;

    // Get input from user
    printf("Enter value of n: ");
    scanf("%lld", &n);

    // Get number of threads
    printf("Enter number of threads: ");
    scanf("%d", &thread_count);

    // Start timing
    start_time = omp_get_wtime();

    // Parallel loop using OpenMP
#pragma omp parallel for num_threads(thread_count) \
        reduction(+:result) schedule(static,1)

    for (long long i = 1; i <= n; i++) {

        result += i * i;
    }

    // End timing
    end_time = omp_get_wtime();

    // Print result
    printf("\nSquare pyramid number = %lld\n", result);

    printf("Execution Time (OpenMP): %f seconds\n",
        end_time - start_time);

    return 0;
}