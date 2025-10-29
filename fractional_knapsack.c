#include <stdio.h>
#include <time.h>

void fractionalKnapsack(int n, float weight[], float profit[], float capacity) {
    float ratio[20], temp;
    int i, j;
    float total_profit = 0.0;

    // Calculate profit/weight ratio
    for (i = 0; i < n; i++)
        ratio[i] = profit[i] / weight[i];

    // Sort by ratio in descending order
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (ratio[i] < ratio[j]) {
                temp = ratio[i];
                ratio[i] = ratio[j];

                temp = weight[i];
                weight[i] = weight[j];

                temp = profit[i];
                profit[i] = profit[j];
            }
        }
    }

    float remain = capacity;
    for (i = 0; i < n; i++) {
        if (weight[i] <= remain) {
            total_profit += profit[i];
            remain -= weight[i];
        } else {
            total_profit += ratio[i] * remain;
            break;
        }
    }

    printf("\nMaximum Profit (Fractional Knapsack) = %.2f\n", total_profit);
}

int main() {
    int n, i;
    float weight[20], profit[20], capacity;
    clock_t start, end;
    double time_taken;

    printf("Enter number of items: ");
    scanf("%d", &n);

    printf("Enter weight and profit of each item:\n");
    for (i = 0; i < n; i++) {
        printf("Item %d weight: ", i + 1);
        scanf("%f", &weight[i]);
        printf("Item %d profit: ", i + 1);
        scanf("%f", &profit[i]);
    }

    printf("Enter knapsack capacity: ");
    scanf("%f", &capacity);

    start = clock(); // start time

    fractionalKnapsack(n, weight, profit, capacity);

    end = clock(); // end time
    time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("Execution Time: %f seconds\n", time_taken);

    return 0;
}
