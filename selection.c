#include <stdio.h>
#include <stdlib.h>
#include <time.h>
// Selection Sort function
void selectionSort(int arr[], int n) {
    for(int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for(int j = i + 1; j < n; j++) {
            if(arr[j] < arr[minIndex])
                minIndex = j;
        }
        // Swap if minIndex changed
        if(minIndex != i) {
            int temp = arr[i];
            arr[i] = arr[minIndex];
            arr[minIndex] = temp;
        }
    }
}
// Function to generate random array
void generateRandomArray(int arr[], int n) {
    for(int i = 0; i < n; i++)
        arr[i] = rand() % 100000;  // Random integers
}
int main() {
    int sizes[] = {1000, 3000, 6000, 10000, 15000}; // Limited sizes, since Selection Sort is O(n^2)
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
            generateRandomArray(arr, n); // regenerate before each run
            selectionSort(arr, n);
        }
        clock_t end = clock();
        double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC / 100.0;
        printf("Time taken to sort %d elements using selection sort: %f seconds\n", n, time_taken);
        free(arr);
    }
    return 0;
}
