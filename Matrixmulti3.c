#include <stdio.h>
#include <stdlib.h>
#include <time.h>
// Allocate a matrix dynamically
int** allocateMatrix(int n) {
    int **mat = malloc(n * sizeof(int*));
    for(int i = 0; i < n; i++)
        mat[i] = malloc(n * sizeof(int));
    return mat;
}
// Free a dynamically allocated matrix
void freeMatrix(int **mat, int n) {
    for(int i = 0; i < n; i++)
        free(mat[i]);
    free(mat);
}
// Add two matrices
void add(int n, int **A, int **B, int **R) {
    for(int i = 0;i<n;i++)
        for(int j = 0;j<n;j++)
            R[i][j] = A[i][j] + B[i][j];
}
// Subtract two matrices
void sub(int n, int **A, int **B, int **R) {
    for(int i = 0;i<n;i++)
        for(int j = 0;j<n;j++)
            R[i][j] = A[i][j] - B[i][j];
}
// Standard multiplication
void standard(int n, int **A, int **B, int **R) {
    for(int i = 0;i<n;i++)
        for(int j = 0;j<n;j++) {
            R[i][j] = 0;
            for(int k = 0;k<n;k++)
                R[i][j] += A[i][k] * B[k][j];
        }
}
// Iterative method (using standard multiplication)
void iterative(int n, int **A, int **B, int **R) {
    standard(n, A, B, R);
}
// Recursive divide and conquer multiplication
void recursive(int n, int **A, int **B, int **R) {
    if(n == 1) {
        R[0][0] = A[0][0] * B[0][0];
        return;
    }
    int m = n/2;
    // Allocate submatrices
    int **A11 = allocateMatrix(m), **A12 = allocateMatrix(m), **A21 = allocateMatrix(m), **A22 = allocateMatrix(m);
    int **B11 = allocateMatrix(m), **B12 = allocateMatrix(m), **B21 = allocateMatrix(m), **B22 = allocateMatrix(m);
    int **C11 = allocateMatrix(m), **C12 = allocateMatrix(m), **C21 = allocateMatrix(m), **C22 = allocateMatrix(m);
    int **T1 = allocateMatrix(m), **T2 = allocateMatrix(m);
    // Divide A and B
    for(int i=0;i<m;i++)
        for(int j=0;j<m;j++){
            A11[i][j] = A[i][j];
            A12[i][j] = A[i][j+m];
            A21[i][j] = A[i+m][j];
            A22[i][j] = A[i+m][j+m];
            B11[i][j] = B[i][j];
            B12[i][j] = B[i][j+m];
            B21[i][j] = B[i+m][j];
            B22[i][j] = B[i+m][j+m];
        }
    // C11 = A11*B11 + A12*B21
    recursive(m, A11, B11, C11);
    recursive(m, A12, B21, T1);
    add(m, C11, T1, C11);
    // C12 = A11*B12 + A12*B22
    recursive(m, A11, B12, C12);
    recursive(m, A12, B22, T1);
    add(m, C12, T1, C12);
    // C21 = A21*B11 + A22*B21
    recursive(m, A21, B11, C21);
    recursive(m, A22, B21, T1);
    add(m, C21, T1, C21);
    // C22 = A21*B12 + A22*B22
    recursive(m, A21, B12, C22);
    recursive(m, A22, B22, T1);
    add(m, C22, T1, C22);
    // Combine into result R
    for(int i=0;i<m;i++)
        for(int j=0;j<m;j++){
            R[i][j] = C11[i][j];
            R[i][j+m] = C12[i][j];
            R[i+m][j] = C21[i][j];
            R[i+m][j+m] = C22[i][j];
        }

    // Free temporary matrices
    freeMatrix(A11,m); freeMatrix(A12,m); freeMatrix(A21,m); freeMatrix(A22,m);
    freeMatrix(B11,m); freeMatrix(B12,m); freeMatrix(B21,m); freeMatrix(B22,m);
    freeMatrix(C11,m); freeMatrix(C12,m); freeMatrix(C21,m); freeMatrix(C22,m);
    freeMatrix(T1,m); freeMatrix(T2,m);
}
// Strassen’s multiplication with threshold
void strassen(int n, int **A, int **B, int **R) {
    if(n <= 64) {
        standard(n, A, B, R);
        return;
    }
    int m = n/2;
    int **A11 = allocateMatrix(m), **A12 = allocateMatrix(m), **A21 = allocateMatrix(m), **A22 = allocateMatrix(m);
    int **B11 = allocateMatrix(m), **B12 = allocateMatrix(m), **B21 = allocateMatrix(m), **B22 = allocateMatrix(m);
    int **M1 = allocateMatrix(m), **M2 = allocateMatrix(m), **M3 = allocateMatrix(m), **M4 = allocateMatrix(m);
    int **M5 = allocateMatrix(m), **M6 = allocateMatrix(m), **M7 = allocateMatrix(m);
    int **T1 = allocateMatrix(m), **T2 = allocateMatrix(m);
    int **C11 = allocateMatrix(m), **C12 = allocateMatrix(m), **C21 = allocateMatrix(m), **C22 = allocateMatrix(m);
    // Divide A and B
    for(int i=0;i<m;i++)
        for(int j=0;j<m;j++){
            A11[i][j] = A[i][j];
            A12[i][j] = A[i][j+m];
            A21[i][j] = A[i+m][j];
            A22[i][j] = A[i+m][j+m];
            B11[i][j] = B[i][j];
            B12[i][j] = B[i][j+m];
            B21[i][j] = B[i+m][j];
            B22[i][j] = B[i+m][j+m];
        }
    // M1 = (A11+A22)*(B11+B22)
    add(m, A11, A22, T1);
    add(m, B11, B22, T2);
    strassen(m, T1, T2, M1);
    // M2 = (A21+A22)*B11
    add(m, A21, A22, T1);
    strassen(m, T1, B11, M2);
    // M3 = A11*(B12-B22)
    sub(m, B12, B22, T1);
    strassen(m, A11, T1, M3);
    // M4 = A22*(B21-B11)
    sub(m, B21, B11, T1);
    strassen(m, A22, T1, M4);
    // M5 = (A11+A12)*B22
    add(m, A11, A12, T1);
    strassen(m, T1, B22, M5);
    // M6 = (A21-A11)*(B11+B12)
    sub(m, A21, A11, T1);
    add(m, B11, B12, T2);
    strassen(m, T1, T2, M6);
    // M7 = (A12-A22)*(B21+B22)
    sub(m, A12, A22, T1);
    add(m, B21, B22, T2);
    strassen(m, T1, T2, M7);
    // C11 = M1 + M4 - M5 + M7
    add(m, M1, M4, T1);
    sub(m, T1, M5, T2);
    add(m, T2, M7, C11);
    // C12 = M3 + M5
    add(m, M3, M5, C12);
    // C21 = M2 + M4
    add(m, M2, M4, C21);
    // C22 = M1 - M2 + M3 + M6
    sub(m, M1, M2, T1);
    add(m, T1, M3, T2);
    add(m, T2, M6, C22);
    // Combine into result R
    for(int i=0;i<m;i++)
        for(int j=0;j<m;j++){
            R[i][j] = C11[i][j];
            R[i][j+m] = C12[i][j];
            R[i+m][j] = C21[i][j];
            R[i+m][j+m] = C22[i][j];
        }
    // Free temporary matrices
    freeMatrix(A11,m); freeMatrix(A12,m); freeMatrix(A21,m); freeMatrix(A22,m);
    freeMatrix(B11,m); freeMatrix(B12,m); freeMatrix(B21,m); freeMatrix(B22,m);
    freeMatrix(M1,m); freeMatrix(M2,m); freeMatrix(M3,m); freeMatrix(M4,m);
    freeMatrix(M5,m); freeMatrix(M6,m); freeMatrix(M7,m);
    freeMatrix(T1,m); freeMatrix(T2,m);
    freeMatrix(C11,m); freeMatrix(C12,m); freeMatrix(C21,m); freeMatrix(C22,m);
}

int main() {
    int n;
    printf("Enter matrix size (power of 2, e.g., 512, 1024): ");
    scanf("%d", &n);
    int **A = allocateMatrix(n);
    int **B = allocateMatrix(n);
    int **R = allocateMatrix(n);
    srand(time(0));
    for(int i=0;i<n;i++)
        for(int j=0;j<n;j++){
            A[i][j] = rand() % 10;
            B[i][j] = rand() % 10;
        }

    clock_t start, end;
    start = clock();
    iterative(n, A, B, R);
    end = clock();
    printf("Iterative: %.5f sec\n", (double)(end - start) / CLOCKS_PER_SEC);
    start = clock();
    recursive(n, A, B, R);
    end = clock();
    printf("Recursive: %.5f sec\n", (double)(end - start) / CLOCKS_PER_SEC);
    start = clock();
    strassen(n, A, B, R);
    end = clock();
    printf("Strassen : %.5f sec\n", (double)(end - start) / CLOCKS_PER_SEC);
    freeMatrix(A, n);
    freeMatrix(B, n);
    freeMatrix(R, n);
    return 0;
}
