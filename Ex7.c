// 0/1 KnapSack Using Greedy
#include <stdio.h>
#define MAXN 50
#define MAXW 1000
int dp[MAXN + 1][MAXW + 1];
int main(void) {
    int n, W, i, w, take, totalW = 0, wt[MAXN], val[MAXN];
    printf("Enter number of items (max %d): ", MAXN);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAXN) {
        printf("Invalid input.\n");
        return 1;
    }
    for (i = 0; i < n; i++) {
        printf("Item %d - enter weight and value: ", i + 1);
        if (scanf("%d %d", &wt[i], &val[i]) != 2 || wt[i] <= 0) {
            printf("Invalid item.\n");
            return 1;
        }
    }
    printf("Enter knapsack capacity (max %d): ", MAXW);
    if (scanf("%d", &W) != 1 || W < 1 || W > MAXW) {
        printf("Invalid capacity.\n");
        return 1;
    }
    for (i = 0; i <= n; i++)
        for (w = 0; w <= W; w++) {
            if (i == 0 || w == 0) dp[i][w] = 0;
            else if (wt[i - 1] <= w) {
                take = val[i - 1] + dp[i - 1][w - wt[i - 1]];
                dp[i][w] = take > dp[i - 1][w] ? take : dp[i - 1][w];
            } else dp[i][w] = dp[i - 1][w];
        }
    printf("\nItems selected:\n");
    w = W;
    for (i = n; i > 0; i--)
        if (dp[i][w] != dp[i - 1][w]) {
            printf("Item %d (weight %d, value %d)\n", i, wt[i - 1], val[i - 1]);
            w -= wt[i - 1];
            totalW += wt[i - 1];
        }
    printf("\nTotal weight = %d\nMaximum value = %d\n", totalW, dp[n][W]);
    return 0;
}

//0/1 Knapsack using DP:
#include <stdio.h>
#define MAXN 50
#define MAXW 1000
int dp[MAXN + 1][MAXW + 1];
int main(void) {
    int n, W, i, w, take, totalW = 0, wt[MAXN], val[MAXN];
    printf("Enter number of items (max %d): ", MAXN);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAXN) {
        printf("Invalid input.\n");
        return 1;
    }
    for (i = 0; i < n; i++) {
        printf("Item %d - enter weight and value: ", i + 1);
        if (scanf("%d %d", &wt[i], &val[i]) != 2 || wt[i] <= 0) {
            printf("Invalid item.\n");
            return 1;
        }
    }
    printf("Enter knapsack capacity (max %d): ", MAXW);
    if (scanf("%d", &W) != 1 || W < 1 || W > MAXW) {
        printf("Invalid capacity.\n");
        return 1;
    }
    for (i = 0; i <= n; i++)
        for (w = 0; w <= W; w++) {
            if (i == 0 || w == 0) dp[i][w] = 0;
            else if (wt[i - 1] <= w) {
                take = val[i - 1] + dp[i - 1][w - wt[i - 1]];
                dp[i][w] = take > dp[i - 1][w] ? take : dp[i - 1][w];
            } else dp[i][w] = dp[i - 1][w];
        }
    printf("\nItems selected:\n");
    w = W;
    for (i = n; i > 0; i--)
        if (dp[i][w] != dp[i - 1][w]) {
            printf("Item %d (weight %d, value %d)\n", i, wt[i - 1], val[i - 1]);
            w -= wt[i - 1];
            totalW += wt[i - 1];
        }
    printf("\nTotal weight = %d\nMaximum value = %d\n", totalW, dp[n][W]);
    return 0;
}