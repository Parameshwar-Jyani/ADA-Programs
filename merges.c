#include<stdio.h>
#include<stdlib.h>
#include<time.h>
void merge(int arr[], int left, int mid, int right) {
    int i, j, k, n1, n2;
    n1 = mid - left + 1;
    n2 = right - mid;
    int *L = (int*)malloc(n1 * sizeof(int));
    int *R = (int*)malloc(n2 * sizeof(int));
    for(i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for(j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];
    i = 0;
    j = 0;
    k = left;
    while(i < n1 && j < n2) {
        if(L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }
    while(i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }
    while(j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }
    free(L);
    free(R);
}
void mergeSort(int arr[], int left, int right) {
    if(left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);  
    }
}
void generateRandomArray(int arr[], int n) {
    for(int i = 0; i < n; i++)
        arr[i] = rand() % 100000; // Generate random integers
}
int main(){
    int sizes[] = {1000, 3000, 6000, 10000, 15000, 20000, 25000}; // Array of sizes
    for(int idx = 0; idx < sizeof(sizes) / sizeof(sizes[0]); idx++) {
        int n = sizes[idx];
        int *arr = (int*)malloc(n * sizeof(int));
        if(arr == NULL) {
            printf("Memory allocation failed\n");
            return 1; // Exit if memory allocation fails
        }
        generateRandomArray(arr, n);
        clock_t start = clock();
        for(int i = 0; i < 100; i++) {
            mergeSort(arr, 0, n - 1);
        }
        clock_t end = clock();
        double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC / 100.0;
        printf("Time taken to sort %d elements using merge sort: %f seconds\n", n, time_taken);
        free(arr);
    }
    return 0;
}
