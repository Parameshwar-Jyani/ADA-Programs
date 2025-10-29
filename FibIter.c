#include <stdio.h>
#include <time.h>
int main() {
    int terms[] = {10, 20, 30, 40, 50};
    int num_cases = sizeof(terms) / sizeof(terms[0]);
    clock_t start, end;
    double cpu_time_used;
    for (int t = 0; t < num_cases; t++) {
        int n = terms[t];
        long long int first = 0, second = 1, next;
        printf("\n===== Fibonacci for %d terms =====\n", n);
        start = clock(); // Start time
        printf("Series: ");
        for (int i = 0; i < n; i++) {
            if (i == 0) {
                printf("%lld ", first);
            } else if (i == 1) {
                printf("%lld ", second);
            } else {
                next = first + second;
                first = second;
                second = next;
                printf("%lld ", next);
            }
        }
        end = clock(); // End time
        cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
        printf("\nTime taken (iterative): %f seconds\n", cpu_time_used);
    }
    return 0;
}
