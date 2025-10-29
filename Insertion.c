#include <stdio.h>
#include <stdlib.h>
#include <time.h>
// Insertion Sort function
void insertionSort(int arr[], int n) {
    for(int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        // Move elements greater than key, one position ahead
        while(j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}
// Function to generate random array
void generateRandomArray(int arr[], int n) {
    for(int i = 0; i < n; i++)
        arr[i] = rand() % 100000;  // Random integers
}
int main() {
    int sizes[] = {1000, 3000, 6000, 10000, 15000}; // Fewer sizes because Insertion Sort is slower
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
            insertionSort(arr, n);
        }
        clock_t end = clock();
        double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC / 100.0;
        printf("Time taken to sort %d elements using insertion sort: %f seconds\n", n, time_taken);

        free(arr);
    }
    return 0;
}
