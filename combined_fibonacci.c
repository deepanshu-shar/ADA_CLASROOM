#include <stdio.h>
#include <time.h>
#include <string.h>

//  Recursive 
int fib_recursive(int n) {
    if (n == 0) return 0;
    if (n == 1) return 1;
    return fib_recursive(n-1) + fib_recursive(n-2);
}

//  Iterative 
void fib_iterative(int n) {
    int a = 0, b = 1, next;
    for (int i = 0; i < n; i++) {
        if (i <= 1)
            next = i;
        else {
            next = a + b;
            a = b;
            b = next;
        }
        printf("%d ", next);
    }
}

//  Memoization 
int dp[1000];
int fib_memo(int n) {
    if (n == 0) return 0;
    if (n == 1) return 1;
    if (dp[n] != -1) return dp[n];
    dp[n] = fib_memo(n-1) + fib_memo(n-2);
    return dp[n];
}

//  Bottom-up DP 
void fib_bottomup(int n) {
    int dp[n+1];
    dp[0] = 0;
    dp[1] = 1;
    printf("%d %d ", dp[0], dp[1]);
    for (int i = 2; i < n; i++) {
        dp[i] = dp[i-1] + dp[i-2];
        printf("%d ", dp[i]);
    }
}

int main() {
    int n;
    printf("Enter number of terms: ");
    scanf("%d", &n);

    clock_t start, end;
    double time_taken;

    // Recursive
    printf("\nRecursive Fibonacci: ");
    start = clock();
    for (int i = 0; i < n; i++)
        printf("%d ", fib_recursive(i));
    end = clock();
    time_taken = (double)(end - start) / CLOCKS_PER_SEC;
    printf("\nTime taken (Recursive): %f seconds\n", time_taken);

    // Iterative
    printf("\nIterative Fibonacci: ");
    start = clock();
    fib_iterative(n);
    end = clock();
    time_taken = (double)(end - start) / CLOCKS_PER_SEC;
    printf("\nTime taken (Iterative): %f seconds\n", time_taken);

    // Memoization
    memset(dp, -1, sizeof(dp));
    printf("\nMemoization Fibonacci: ");
    start = clock();
    for (int i = 0; i < n; i++)
        printf("%d ", fib_memo(i));
    end = clock();
    time_taken = (double)(end - start) / CLOCKS_PER_SEC;
    printf("\nTime taken (Memoization): %f seconds\n", time_taken);

    // Bottom-up DP
    printf("\nBottom-up DP Fibonacci: ");
    start = clock();
    fib_bottomup(n);
    end = clock();
    time_taken = (double)(end - start) / CLOCKS_PER_SEC;
    printf("\nTime taken (Bottom-up DP): %f seconds\n", time_taken);

    return 0;
}






