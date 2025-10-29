#include <stdio.h>
#include <time.h>
#define MAX 100
long long int memo[MAX];
// Top-down (recursive + memoization) Fibonacci
long long int fibonacci(int n) {
    if (n == 0) return 0;
    if (n == 1) return 1;
    if (memo[n] != -1) return memo[n]; // Already computed
    memo[n] = fibonacci(n - 1) + fibonacci(n - 2);
    return memo[n];
}
int main() {
    int terms[] = {10, 20, 30, 40, 50};
    int num_cases = sizeof(terms) / sizeof(terms[0]);
    clock_t start, end;
    double cpu_time_used;
    for (int t = 0; t < num_cases; t++) {
        int n = terms[t];
        // Initialize memo array with -1
        for (int i = 0; i <= n; i++) memo[i] = -1;
        printf("\n===== Fibonacci for %d terms =====\n", n);
        start = clock(); // Start time
        printf("Series: ");
        for (int i = 0; i < n; i++) {
            printf("%lld ", fibonacci(i));
        }
        end = clock(); // End time
        cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
        printf("\nTime taken (top-down): %f seconds\n", cpu_time_used);
    }
    return 0;
}
