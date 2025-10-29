#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void generateMatrix(int n, int mat[n][n]) {
    for(int i=0; i<n; i++)
        for(int j=0; j<n; j++)
            mat[i][j] = rand() % 10;
}

int multiplyRecursiveHelper(int n, int A[n][n], int B[n][n], int i, int j, int k) {
    if(k == n) return 0;
    return A[i][k] * B[k][j] + multiplyRecursiveHelper(n, A, B, i, j, k+1);
}

void multiplyRecursive(int n, int A[n][n], int B[n][n], int C[n][n], int i, int j) {
    if(i == n) return;
    if(j == n) {
        multiplyRecursive(n, A, B, C, i+1, 0);
        return;
    }
    C[i][j] = multiplyRecursiveHelper(n, A, B, i, j, 0);
    multiplyRecursive(n, A, B, C, i, j+1);
}

int main() {
    int n;
    printf("enter the size of matrix (power of 2 )");
    scanf("%d", &n);

    int A[n][n], B[n][n], C[n][n];
    generateMatrix(n, A);
    generateMatrix(n, B);

    clock_t start = clock();
    multiplyRecursive(n, A, B, C, 0, 0);
    clock_t end = clock();

    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;
    printf("%f\n", time_taken);

    return 0;
}
