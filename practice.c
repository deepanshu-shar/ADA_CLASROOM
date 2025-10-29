#include <stdio.h>
#include <time.h>

unsigned long long fib_rec(int n) {
    if (n < 0) {
        printf("Enter a positive number\n");
        return -1;
    }
    if (n <= 1)
        return n;
    return fib_rec(n - 1) + fib_rec(n - 2);
}

unsigned long long fib_iterative(int n) {
    if (n <= 1)
        return n;
    unsigned long long a = 0, b = 1, c;
    for (int i = 2; i <= n; i++) {
        c = a + b;
        a = b;
        b = c;
    }
    return b;
}

unsigned long long fib_memo(int n, unsigned long long arr[]) {
    if (n <= 1)
        return n;
    if (arr[n] != (unsigned long long)-1)
        return arr[n];
    arr[n] = fib_memo(n - 1, arr) + fib_memo(n - 2, arr);
    return arr[n];
}

unsigned long long fib_tabulation(int n) {
    unsigned long long arr[n + 1];
    arr[0] = 0;
    if (n > 0)
        arr[1] = 1;
    for (int i = 2; i <= n; i++)
        arr[i] = arr[i - 1] + arr[i - 2];
    return arr[n];
}

int main() {
    int n = 60;

    // clock_t start = clock();
    // printf("Fibonacci(%d) using recursion: %llu\n", n, fib_rec(n)); // Warning: very slow!
    // clock_t end = clock();
    // printf("Execution time: %f seconds\n\n", (double)(end - start) / CLOCKS_PER_SEC);

    clock_t start2 = clock();
    printf("Fibonacci(%d) using iteration: %llu\n", n, fib_iterative(n));
    clock_t end2 = clock();
    printf("Execution time: %f seconds\n\n", (double)(end2 - start2) / CLOCKS_PER_SEC);

    unsigned long long arr[n + 1];
    for (int i = 0; i <= n; i++)
        arr[i] = -1;

    clock_t s1 = clock();
    unsigned long long result1 = fib_memo(n, arr);
    clock_t e1 = clock();
    printf("Fibonacci(%d) using memoization: %llu\n", n, result1);
    printf("Execution time: %f seconds\n\n", (double)(e1 - s1) / CLOCKS_PER_SEC);

    clock_t s2 = clock();
    unsigned long long result2 = fib_tabulation(n);
    clock_t e2 = clock();
    printf("Fibonacci(%d) using tabulation: %llu\n", n, result2);
    printf("Execution time: %f seconds\n", (double)(e2 - s2) / CLOCKS_PER_SEC);

    return 0;
}
