#include <stdio.h>
#include <stdlib.h>
#include <time.h>
int binarySearch(int arr[], int n, int key){
    int low = 0, high = n - 1;
    while (low <= high){
        int mid = low + (high - low) / 2;
        if (arr[mid] == key)
            return mid;
        else if (arr[mid] < key)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;
}
void generateSortedArray(int arr[], int n){
    for (int i = 0; i < n; i++)
        arr[i] = i;
}
int main(){
    int key, result;
    double time_taken;
    int n[] = {10, 100, 500, 1000, 10000, 50000, 100000, 500000, 1000000};
    for (int i = 0; i < 9; i++){
        int o = n[i];
        int *arr = malloc(o * sizeof(int));
        if (!arr){
            printf("Memory allocation failed.\n");
            return 1;
        }
        generateSortedArray(arr, o);
        key = -1; // Worst case
        clock_t start = clock();
        for (int rep = 0; rep < 100000; rep++){
            result = binarySearch(arr, o, key);
        }
        clock_t end = clock();
        time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
        double avg_time = time_taken / 100000.0;
        printf("Average time per search for n = %d: %.10lf seconds\n", o, avg_time);
        free(arr);
    }
    return 0;
}
