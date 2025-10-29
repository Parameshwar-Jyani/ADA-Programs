#include <stdio.h>
#include <stdlib.h>
#include <time.h>
// Add two matrices
void add(int size, int A[size][size], int B[size][size], int result[size][size]) {
    for (int i = 0; i < size; i++)
        for (int j = 0; j < size; j++)
            result[i][j] = A[i][j] + B[i][j];
}
// Subtract two matrices
void subtract(int size, int A[size][size], int B[size][size], int result[size][size]) {
    for (int i = 0; i < size; i++)
        for (int j = 0; j < size; j++)
            result[i][j] = A[i][j] - B[i][j];
}
// Standard multiplication for base case
void standardMultiply(int size, int A[size][size], int B[size][size], int result[size][size]) {
    for (int i = 0; i < size; i++)
        for (int j = 0; j < size; j++) {
            result[i][j] = 0;
            for (int k = 0; k < size; k++)
                result[i][j] += A[i][k] * B[k][j];
        }
}
// Divide and conquer matrix multiplication
void divideAndConquer(int size, int A[size][size], int B[size][size], int result[size][size]) {
    if (size == 1) {
        result[0][0] = A[0][0] * B[0][0];
        return;
    }
    int newSize = size / 2;
    int A11[newSize][newSize], A12[newSize][newSize], A21[newSize][newSize], A22[newSize][newSize];
    int B11[newSize][newSize], B12[newSize][newSize], B21[newSize][newSize], B22[newSize][newSize];
    int C11[newSize][newSize], C12[newSize][newSize], C21[newSize][newSize], C22[newSize][newSize];
    int temp1[newSize][newSize], temp2[newSize][newSize];
    // Divide matrices A and B
    for (int i = 0; i < newSize; i++)
        for (int j = 0; j < newSize; j++) {
            A11[i][j] = A[i][j];
            A12[i][j] = A[i][j + newSize];
            A21[i][j] = A[i + newSize][j];
            A22[i][j] = A[i + newSize][j + newSize];
            B11[i][j] = B[i][j];
            B12[i][j] = B[i][j + newSize];
            B21[i][j] = B[i + newSize][j];
            B22[i][j] = B[i + newSize][j + newSize];
        }
    // C11 = A11*B11 + A12*B21
    divideAndConquer(newSize, A11, B11, temp1);
    divideAndConquer(newSize, A12, B21, temp2);
    add(newSize, temp1, temp2, C11);
    // C12 = A11*B12 + A12*B22
    divideAndConquer(newSize, A11, B12, temp1);
    divideAndConquer(newSize, A12, B22, temp2);
    add(newSize, temp1, temp2, C12);
    // C21 = A21*B11 + A22*B21
    divideAndConquer(newSize, A21, B11, temp1);
    divideAndConquer(newSize, A22, B21, temp2);
    add(newSize, temp1, temp2, C21);
    // C22 = A21*B12 + A22*B22
    divideAndConquer(newSize, A21, B12, temp1);
    divideAndConquer(newSize, A22, B22, temp2);
    add(newSize, temp1, temp2, C22);
    // Combine results into the final matrix
    for (int i = 0; i < newSize; i++)
        for (int j = 0; j < newSize; j++) {
            result[i][j] = C11[i][j];
            result[i][j + newSize] = C12[i][j];
            result[i + newSize][j] = C21[i][j];
            result[i + newSize][j + newSize] = C22[i][j];
        }
}
// Initialize matrix with random numbers
void initializeMatrix(int size, int matrix[size][size]) {
    for (int i = 0; i < size; i++)
        for (int j = 0; j < size; j++)
            matrix[i][j] = rand() % 10;
}
int main() {
    srand(time(0));
    int sizes[] = {64, 128, 256}; // Sizes for testing
    int numTests = sizeof(sizes) / sizeof(sizes[0]);
    int repeat = 3; // Repeat to average timing
    for (int t = 0; t < numTests; t++) {
        int size = sizes[t];
        int (*matrixA)[size] = malloc(sizeof(int[size][size]));
        int (*matrixB)[size] = malloc(sizeof(int[size][size]));
        int (*result)[size] = malloc(sizeof(int[size][size]));
        if (!matrixA || !matrixB || !result) {
            printf("Memory allocation failed for size %d\n", size);
            return 1;
        }
        initializeMatrix(size, matrixA);
        initializeMatrix(size, matrixB);
        clock_t start = clock();
        for (int r = 0; r < repeat; r++) {
            divideAndConquer(size, matrixA, matrixB, result);
        }
        clock_t end = clock();
        double time_taken = (double)(end - start) / CLOCKS_PER_SEC / repeat;
        printf("Matrix Size: %d x %d -> Average Execution Time: %.5f seconds\n", size, size, time_taken);
        free(matrixA);
        free(matrixB);
        free(result);
    }
    return 0;
}
