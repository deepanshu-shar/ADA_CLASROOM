#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 1024 // maximum matrix size

void generateMatrix(int n, int mat[n][n]) {
    for(int i=0; i<n; i++)
        for(int j=0; j<n; j++)
            mat[i][j] = rand() % 10;
}

void multiplyIterative(int n, int A[n][n], int B[n][n], int C[n][n]) {
    for(int i=0; i<n; i++) {
        for(int j=0; j<n; j++) {
            C[i][j] = 0;
            for(int k=0; k<n; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}

int main() {
    int n;
    printf("Enter matrix size (n x n): ");
    scanf("%d", &n);

    int A[n][n], B[n][n], C[n][n];
    generateMatrix(n, A);
    generateMatrix(n, B);

    clock_t start = clock();
    multiplyIterative(n, A, B, C);
    clock_t end = clock();

    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Execution time for size %d x %d = %f seconds\n", n, n, time_taken);

    return 0;
}
 