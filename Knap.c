#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
double getTimeInSeconds(LARGE_INTEGER start, LARGE_INTEGER end, LARGE_INTEGER freq) {
    return (double)(end.QuadPart - start.QuadPart) / freq.QuadPart;
}
// Function to solve 0/1 Knapsack using Dynamic Programming
int knapsackDP(int values[], int weights[], int n, int capacity) {
    int i, w;
    int **dp = (int**)malloc((n+1)*sizeof(int*));
    for(i=0;i<=n;i++)
        dp[i] = (int*)malloc((capacity+1)*sizeof(int));

    for(i=0;i<=n;i++) {
        for(w=0;w<=capacity;w++) {
            if(i==0 || w==0)
                dp[i][w]=0;
            else if(weights[i-1]<=w)
                dp[i][w] = (values[i-1] + dp[i-1][w - weights[i-1]] > dp[i-1][w]) ? 
                             values[i-1] + dp[i-1][w - weights[i-1]] : dp[i-1][w];
            else
                dp[i][w] = dp[i-1][w];
        }
    }
    int result = dp[n][capacity];
    // Free memory
    for(i=0;i<=n;i++)
        free(dp[i]);
    free(dp);
    return result;
}
int main() {
    int capacity = 100;
    LARGE_INTEGER start, end, freq;
    double elapsed;
    int result;
    QueryPerformanceFrequency(&freq); // Timer frequency
    // Case 1: 3 items
    int values1[] = {10,20,35};
    int weights1[] = {15,20,10};
    QueryPerformanceCounter(&start);
    result = knapsackDP(values1, weights1, 3, capacity);
    QueryPerformanceCounter(&end);
    elapsed = getTimeInSeconds(start,end,freq);
    printf("Case 1 (3 items): Max Value=%d | Time=%lf sec\n", result, elapsed);
    // Case 2: 4 items
    int values2[] = {10,20,35,40};
    int weights2[] = {15,20,10,15};
    QueryPerformanceCounter(&start);
    result = knapsackDP(values2, weights2, 4, capacity);
    QueryPerformanceCounter(&end);
    elapsed = getTimeInSeconds(start,end,freq);
    printf("Case 2 (4 items): Max Value=%d | Time=%lf sec\n", result, elapsed);
    // Case 3: 5 items
    int values3[] = {10,20,35,40,50};
    int weights3[] = {15,20,10,15,25};
    QueryPerformanceCounter(&start);
    result = knapsackDP(values3, weights3, 5, capacity);
    QueryPerformanceCounter(&end);
    elapsed = getTimeInSeconds(start,end,freq);
    printf("Case 3 (5 items): Max Value=%d | Time=%lf sec\n", result, elapsed);
    // Case 4: 6 items
    int values4[] = {10,20,35,40,50,60};
    int weights4[] = {15,20,10,15,25,35};
    QueryPerformanceCounter(&start);
    result = knapsackDP(values4, weights4, 6, capacity);
    QueryPerformanceCounter(&end);
    elapsed = getTimeInSeconds(start,end,freq);
    printf("Case 4 (6 items): Max Value=%d | Time=%lf sec\n", result, elapsed);
    return 0;
}