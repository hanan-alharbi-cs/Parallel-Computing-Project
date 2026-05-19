#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <time.h>
// Program to calculate Square Pyramidal Number using serial approach
int main() {
    long long n;
    long long result = 0;
    double time_spent = 0.0;
    // Get the user's (n)
    printf("Enter value of n ( Ex: 100000, 500000, 1000000): ");
    scanf("%lld", &n);
    // Start measuring execution time
    clock_t Start = clock();
    // Calculate the sum of squares from 1 to  n >>>  P = 1 ^2 + 2 ^2 + 3 ^2 + ... . + n^ 2
    for (long long i = 1; i <= n; i++) {
        long long square = i * i;
        result += square;
    }
    // End timing
    clock_t End = clock();
    // Calculate the elapsed time in seconds
    time_spent = (double)(End - Start) / CLOCKS_PER_SEC;
    // Print the results
    printf("Square pyramid number = %lld\n", result);
    printf("Execution Time (Serial): %f seconds\n", time_spent);

    return 0;
}