#include <stdio.h>
#include <stdlib.h>
#include <time.h>
// Function to multiply two square matrices iteratively
void multiplyMatrices(int size, int matrixA[size][size], int matrixB[size][size], int result[size][size]) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            result[i][j] = 0;
            for (int k = 0; k < size; k++) {
                result[i][j] += matrixA[i][k] * matrixB[k][j];
            }
        }
    }
}
// Function to initialize matrix with random numbers
void initializeMatrix(int size, int matrix[size][size]) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            matrix[i][j] = rand() % 10; // Random numbers between 0 and 9
        }
    }
}
int main() {
    srand(time(0)); // Seed for random numbers
    int sizes[] = {100, 200, 300, 400, 500}; // Different matrix sizes to test
    int numTests = sizeof(sizes) / sizeof(sizes[0]);
    for (int t = 0; t < numTests; t++) {
        int size = sizes[t];
        // Dynamically allocate memory for matrices
        int (*matrixA)[size] = malloc(sizeof(int[size][size]));
        int (*matrixB)[size] = malloc(sizeof(int[size][size]));
        int (*result)[size] = malloc(sizeof(int[size][size]));
        if (matrixA == NULL || matrixB == NULL || result == NULL) {
            printf("Memory allocation failed for size %d\n", size);
            return 1;
        }
        // Initialize matrices
        initializeMatrix(size, matrixA);
        initializeMatrix(size, matrixB);
        // Measure execution time
        clock_t start = clock();
        multiplyMatrices(size, matrixA, matrixB, result);
        clock_t end = clock();
        double time_taken = (double)(end - start) / CLOCKS_PER_SEC;
        printf("Matrix Size: %d x %d -> Execution Time: %.5f seconds\n", size, size, time_taken);
        // Free memory
        free(matrixA);
        free(matrixB);
        free(result);
    }
    return 0;
}
