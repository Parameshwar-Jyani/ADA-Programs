#include <stdio.h>
#include <time.h>
#define MAX 100
int main() {
    int terms[] = {10, 20, 30, 40, 50};
    int num_cases = sizeof(terms) / sizeof(terms[0]);
    clock_t start, end;
    double cpu_time_used;
    for (int t = 0; t < num_cases; t++) {
        int n = terms[t];
        long long int fib[MAX];
        printf("\n===== Fibonacci for %d terms =====\n", n);
        start = clock(); // Start time
        // Bottom-up calculation
        fib[0] = 0;
        if (n > 1) fib[1] = 1;
        for (int i = 2; i < n; i++) {
            fib[i] = fib[i - 1] + fib[i - 2];
        }
        // Print series
        printf("Series: ");
        for (int i = 0; i < n; i++) {
            printf("%lld ", fib[i]);
        }
        end = clock(); // End time
        cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
        printf("\nTime taken (bottom-up): %f seconds\n", cpu_time_used);
    }
    return 0;
}
