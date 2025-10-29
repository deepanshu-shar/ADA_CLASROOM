#include <stdio.h>
#include <time.h>
#include <stdlib.h>

// ---------- Fractional Knapsack ----------
void fractionalKnapsack(int n, float weight[], float profit[], float capacity) {
    float ratio[500], temp;
    int i, j;
    for (i = 0; i < n; i++)
        ratio[i] = profit[i] / weight[i];

    // Sort by ratio descending
    for (i = 0; i < n - 1; i++)
        for (j = i + 1; j < n; j++)
            if (ratio[i] < ratio[j]) {
                temp = ratio[i]; ratio[i] = ratio[j]; ratio[j] = temp;
                temp = weight[i]; weight[i] = weight[j]; weight[j] = temp;
                temp = profit[i]; profit[i] = profit[j]; profit[j] = temp;
            }

    float totalProfit = 0.0, x[500] = {0.0};
    for (i = 0; i < n; i++) {
        if (capacity == 0) break;
        if (weight[i] <= capacity) { x[i] = 1.0; capacity -= weight[i]; totalProfit += profit[i]; }
        else { x[i] = capacity / weight[i]; totalProfit += x[i] * profit[i]; capacity = 0; }
    }

    // Print total profit (optional)
    printf("Fractional Knapsack Total Profit = %.2f\n", totalProfit);
}

// ---------- 0/1 Knapsack ----------
int max(int a, int b) { return (a > b) ? a : b; }

int knapsack01(int n, int W, int wt[], int val[]) {
    int i, w;
    int **K = (int **)malloc((n+1) * sizeof(int*));
    for (i = 0; i <= n; i++)
        K[i] = (int*)malloc((W+1) * sizeof(int));

    for (i = 0; i <= n; i++)
        for (w = 0; w <= W; w++)
            if (i == 0 || w == 0) K[i][w] = 0;
            else if (wt[i-1] <= w) K[i][w] = max(val[i-1] + K[i-1][w - wt[i-1]], K[i-1][w]);
            else K[i][w] = K[i-1][w];

    int result = K[n][W];

    for(i=0;i<=n;i++) free(K[i]);
    free(K);

    return result;
}

// ---------- MAIN ----------
int main() {
    int n = 200, i;
    float profit1[200], weight1[200];
    int profit2[200], weight2[200];

    // Random dataset
    srand(0);
    for(i=0;i<n;i++){
        profit1[i] = (rand()%500)+50;   // 50–549
        weight1[i] = (rand()%50)+10;    // 10–59
        profit2[i] = (int)profit1[i];
        weight2[i] = (int)weight1[i];
    }

    int capacities[] = {800, 1000, 1200, 1500}; // 4 capacities
    int num_caps = 4;

    printf("Comparing Execution Time of Greedy and DP Knapsack:\n\n");

    for(i=0;i<num_caps;i++){
        int cap = capacities[i];
        clock_t start, end;
        double time_greedy, time_dp;

        // Greedy timing
        start = clock();
        fractionalKnapsack(n, weight1, profit1, (float)cap);
        end = clock();
        time_greedy = ((double)(end - start))/CLOCKS_PER_SEC;

        // DP timing
        start = clock();
        knapsack01(n, cap, weight2, profit2);
        end = clock();
        time_dp = ((double)(end - start))/CLOCKS_PER_SEC;

        printf("Capacity: %d\tGreedy Time: %lf sec\tDP Time: %lf sec\n", cap, time_greedy, time_dp);
    }

    return 0;
}
