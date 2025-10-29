#include <stdio.h>
#include <time.h>

int max(int a, int b) {
    return (a > b) ? a : b;
}

int knapsack(int n, int weight[], int profit[], int capacity) {
    int dp[50][50];
    int i, w;

    for (i = 0; i <= n; i++) {
        for (w = 0; w <= capacity; w++) {
            if (i == 0 || w == 0)
                dp[i][w] = 0;
            else if (weight[i - 1] <= w)
                dp[i][w] = max(profit[i - 1] + dp[i - 1][w - weight[i - 1]], dp[i - 1][w]);
            else
                dp[i][w] = dp[i - 1][w];
        }
    }

    return dp[n][capacity];
}

int main() {
    int n, i, capacity;
    int weight[20], profit[20];
    clock_t start, end;
    double time_taken;

    printf("Enter number of items: ");
    scanf("%d", &n);

    printf("Enter weight and profit of each item:\n");
    for (i = 0; i < n; i++) {
        printf("Item %d weight: ", i + 1);
        scanf("%d", &weight[i]);
        printf("Item %d profit: ", i + 1);
        scanf("%d", &profit[i]);
    }

    printf("Enter knapsack capacity: ");
    scanf("%d", &capacity);

    start = clock(); // Start time

    int maxProfit = knapsack(n, weight, profit, capacity);

    end = clock(); // End time
    time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("\nMaximum Profit (0/1 Knapsack) = %d\n", maxProfit);
    printf("Execution Time: %f seconds\n", time_taken);

    return 0;
}
