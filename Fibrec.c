#include <stdio.h>
#include <time.h>
// Recursive Fibonacci function
long long int fibonacci(int n) {
    if (n == 0)
        return 0;
    else if (n == 1)
        return 1;
    else
        return fibonacci(n - 1) + fibonacci(n - 2);
}
int main() {
    int terms[] = {10, 20, 30, 40, 45};
    int num_cases = sizeof(terms) / sizeof(terms[0]);
    clock_t start, end;
    double cpu_time_used;
    for (int t = 0; t < num_cases; t++) {
        int n = terms[t];
        printf("\n===== Fibonacci for %d terms =====\n", n);
        // Start time
        start = clock();
        printf("Series: ");
        for (int i = 0; i < n; i++) {
            printf("%lld ", fibonacci(i));
        }
        // End time
        end = clock();
        cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
        printf("\nTime taken: %f seconds\n", cpu_time_used);
    }
    return 0;
}
