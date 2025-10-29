#include <stdio.h>
#include <stdlib.h>
#include <time.h>
// Function to add two matrices
void add(int size, int A[size][size], int B[size][size], int result[size][size]) {
    for (int i = 0; i < size; i++)
        for (int j = 0; j < size; j++)
            result[i][j] = A[i][j] + B[i][j];
}
// Function to subtract two matrices
void subtract(int size, int A[size][size], int B[size][size], int result[size][size]) {
    for (int i = 0; i < size; i++)
        for (int j = 0; j < size; j++)
            result[i][j] = A[i][j] - B[i][j];
}
// Strassen's matrix multiplication
void strassen(int size, int A[size][size], int B[size][size], int result[size][size]) {
    if (size == 1) {
        result[0][0] = A[0][0] * B[0][0];
        return;
    }
    int newSize = size / 2;
    int A11[newSize][newSize], A12[newSize][newSize], A21[newSize][newSize], A22[newSize][newSize];
    int B11[newSize][newSize], B12[newSize][newSize], B21[newSize][newSize], B22[newSize][newSize];
    int M1[newSize][newSize], M2[newSize][newSize], M3[newSize][newSize], M4[newSize][newSize];
    int M5[newSize][newSize], M6[newSize][newSize], M7[newSize][newSize];
    int tempA[newSize][newSize], tempB[newSize][newSize];
    int C11[newSize][newSize], C12[newSize][newSize], C21[newSize][newSize], C22[newSize][newSize];
    // Dividing matrices A and B into 4 submatrices
    for (int i = 0; i < newSize; i++) {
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
    }
    // M1 = (A11 + A22) * (B11 + B22)
    add(newSize, A11, A22, tempA);
    add(newSize, B11, B22, tempB);
    strassen(newSize, tempA, tempB, M1);
    // M2 = (A21 + A22) * B11
    add(newSize, A21, A22, tempA);
    strassen(newSize, tempA, B11, M2);
    // M3 = A11 * (B12 - B22)
    subtract(newSize, B12, B22, tempB);
    strassen(newSize, A11, tempB, M3);
    // M4 = A22 * (B21 - B11)
    subtract(newSize, B21, B11, tempB);
    strassen(newSize, A22, tempB, M4);
    // M5 = (A11 + A12) * B22
    add(newSize, A11, A12, tempA);
    strassen(newSize, tempA, B22, M5);
    // M6 = (A21 - A11) * (B11 + B12)
    subtract(newSize, A21, A11, tempA);
    add(newSize, B11, B12, tempB);
    strassen(newSize, tempA, tempB, M6);
    // M7 = (A12 - A22) * (B21 + B22)
    subtract(newSize, A12, A22, tempA);
    add(newSize, B21, B22, tempB);
    strassen(newSize, tempA, tempB, M7);
    // C11 = M1 + M4 - M5 + M7
    add(newSize, M1, M4, tempA);
    subtract(newSize, tempA, M5, tempB);
    add(newSize, tempB, M7, C11);
    // C12 = M3 + M5
    add(newSize, M3, M5, C12);
    // C21 = M2 + M4
    add(newSize, M2, M4, C21);
    // C22 = M1 - M2 + M3 + M6
    subtract(newSize, M1, M2, tempA);
    add(newSize, tempA, M3, tempB);
    add(newSize, tempB, M6, C22);
    // Combine the 4 submatrices into the final result matrix
    for (int i = 0; i < newSize; i++) {
        for (int j = 0; j < newSize; j++) {
            result[i][j] = C11[i][j];
            result[i][j + newSize] = C12[i][j];
            result[i + newSize][j] = C21[i][j];
            result[i + newSize][j + newSize] = C22[i][j];
        }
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
    int sizes[] = {64, 128}; // Power of 2 sizes for testing
    int numTests = sizeof(sizes) / sizeof(sizes[0]);
    for (int t = 0; t < numTests; t++) {
        int size = sizes[t];
        int (*matrixA)[size] = malloc(sizeof(int[size][size]));
        int (*matrixB)[size] = malloc(sizeof(int[size][size]));
        int (*result)[size] = malloc(sizeof(int[size][size]));
        if (matrixA == NULL || matrixB == NULL || result == NULL) {
            printf("Memory allocation failed for size %d\n", size);
            return 1;
        }
        initializeMatrix(size, matrixA);
        initializeMatrix(size, matrixB);
        clock_t start = clock();
        strassen(size, matrixA, matrixB, result);
        clock_t end = clock();
        double time_taken = (double)(end - start) / CLOCKS_PER_SEC;
        printf("Matrix Size: %d x %d -> Execution Time: %.5f seconds\n", size, size, time_taken);
        free(matrixA);
        free(matrixB);
        free(result);
    }
    return 0;
}
