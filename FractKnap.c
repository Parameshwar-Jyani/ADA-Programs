#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
typedef struct {
    int value, weight;
    double ratio;
} Item;
// Compare function for qsort (descending ratio)
int cmp(const void *a, const void *b) {
    Item *x = (Item*)a;
    Item *y = (Item*)b;
    if (x->ratio < y->ratio) return 1;
    if (x->ratio > y->ratio) return -1;
    return 0;
}
double fractionalKnapsack(Item arr[], int n, int capacity) {
    qsort(arr, n, sizeof(Item), cmp);
    double totalValue = 0.0;
    int currWeight = 0;
    for (int i = 0; i < n; i++) {
        if (currWeight + arr[i].weight <= capacity) {
            currWeight += arr[i].weight;
            totalValue += arr[i].value;
        } else {
            int remain = capacity - currWeight;
            double fraction = (double)remain / arr[i].weight;
            totalValue += arr[i].value * fraction;
            break;
        }
    }
    return totalValue;
}
// Function to calculate elapsed time in seconds
double getTimeInSeconds(LARGE_INTEGER start, LARGE_INTEGER end, LARGE_INTEGER freq) {
    return (double)(end.QuadPart - start.QuadPart) / freq.QuadPart;
}
int main() {
    int capacity = 100;
    LARGE_INTEGER start, end, freq;
    double result, elapsed;

    QueryPerformanceFrequency(&freq); // Timer frequency
    // Case 1: 3 items
    Item case1[] = {{10,15,0},{20,20,0},{35,10,0}};
    for(int i=0;i<3;i++) case1[i].ratio=(double)case1[i].value/case1[i].weight;
    QueryPerformanceCounter(&start);
    result=fractionalKnapsack(case1,3,capacity);
    QueryPerformanceCounter(&end);
    elapsed = getTimeInSeconds(start,end,freq);
    printf("Case 1 (3 items): Max Value=%.2f | Time=%lf sec\n", result, elapsed);
    // Case 2: 4 items
    Item case2[] = {{10,15,0},{20,20,0},{35,10,0},{40,15,0}};
    for(int i=0;i<4;i++) case2[i].ratio=(double)case2[i].value/case2[i].weight;
    QueryPerformanceCounter(&start);
    result=fractionalKnapsack(case2,4,capacity);
    QueryPerformanceCounter(&end);
    elapsed = getTimeInSeconds(start,end,freq);
    printf("Case 2 (4 items): Max Value=%.2f | Time=%lf sec\n", result, elapsed);
    // Case 3: 5 items
    Item case3[] = {{10,15,0},{20,20,0},{35,10,0},{40,15,0},{50,25,0}};
    for(int i=0;i<5;i++) case3[i].ratio=(double)case3[i].value/case3[i].weight;
    QueryPerformanceCounter(&start);
    result=fractionalKnapsack(case3,5,capacity);
    QueryPerformanceCounter(&end);
    elapsed = getTimeInSeconds(start,end,freq);
    printf("Case 3 (5 items): Max Value=%.2f | Time=%lf sec\n", result, elapsed);
    // Case 4: 6 items
    Item case4[] = {{10,15,0},{20,20,0},{35,10,0},{40,15,0},{50,25,0},{60,35,0}};
    for(int i=0;i<6;i++) case4[i].ratio=(double)case4[i].value/case4[i].weight;
    QueryPerformanceCounter(&start);
    result=fractionalKnapsack(case4,6,capacity);
    QueryPerformanceCounter(&end);
    elapsed = getTimeInSeconds(start,end,freq);
    printf("Case 4 (6 items): Max Value=%.2f | Time=%lf sec\n", result, elapsed);
    return 0;
}