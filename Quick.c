#include <stdio.h>
#include <stdlib.h>
#include <time.h>
// Function to swap two elements
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}
// Partition function for Quick Sort
int partition(int arr[], int low, int high) {
    int pivot = arr[high];  // Taking last element as pivot
    int i = (low - 1);
    for(int j = low; j < high; j++) {
        if(arr[j] <= pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return (i + 1);
}
// Quick Sort recursive function
void quickSort(int arr[], int low, int high) {
    if(low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}
// Function to generate random array
void generateRandomArray(int arr[], int n) {
    for(int i = 0; i < n; i++)
        arr[i] = rand() % 100000;  // Generate random integers
}
int main() {
    int sizes[] = {1000, 3000, 6000, 10000, 15000, 20000, 25000}; // Array of sizes
    srand(time(NULL)); // Seed random numbers
    for(int idx = 0; idx < sizeof(sizes) / sizeof(sizes[0]); idx++) {
        int n = sizes[idx];
        int *arr = (int*)malloc(n * sizeof(int));
        if(arr == NULL) {
            printf("Memory allocation failed\n");
            return 1;
        }
        generateRandomArray(arr, n);
        clock_t start = clock();
        for(int i = 0; i < 100; i++) {
            generateRandomArray(arr, n); // regenerate before each sort
            quickSort(arr, 0, n - 1);
        }
        clock_t end = clock();
        double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC / 100.0;
        printf("Time taken to sort %d elements using quick sort: %f seconds\n", n, time_taken);

        free(arr);
    }
    return 0;
}
