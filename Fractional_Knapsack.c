//Fractional Knapsack:
#include <stdio.h>
#include <stdlib.h>
typedef struct {
    int id;
    float weight;
    float profit;
    float ratio;
} Item;
int compare(const void *a, const void *b) {
    Item *itemA = (Item *)a;
    Item *itemB = (Item *)b;
    if (itemA->ratio < itemB->ratio) return 1;
    if (itemA->ratio > itemB->ratio) return -1;
    return 0;
}
void fractionalKnapsack(Item items[], int n, float capacity) {
    float totalProfit = 0.0;
    float currentCapacity = capacity;
    float *fractions = (float *)calloc(n, sizeof(float));
    for (int i = 0; i < n; i++) {
        if (items[i].weight <= currentCapacity) {
            fractions[items[i].id] = 1.0;
            totalProfit += items[i].profit;
            currentCapacity -= items[i].weight;
        }
        else {
            fractions[items[i].id] = currentCapacity / items[i].weight;
            totalProfit += items[i].ratio * currentCapacity;
            currentCapacity = 0; // Knapsack is now full
            break;
        }
    }
    printf("\n--- Selection Result Vector ---\n");
    for (int i = 0; i < n; i++) {
        printf("Item %d: %.2f fraction taken\n", i + 1, fractions[i]);
    }
    printf("\nMaximum profit earned = %.2f\n", totalProfit);
    free(fractions);
}
int main() {
    int n;
    float capacity;
    printf("Enter the number of items: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid number of items.\n");
        return 1;
    }
    Item *items = (Item *)malloc(n * sizeof(Item));
    if (items == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }
    printf("\nEnter the weights and profits of each item:\n");
    for (int i = 0; i < n; i++) {
        items[i].id = i;
        printf("Item %d (Weight Profit): ", i + 1);
        if (scanf("%f %f", &items[i].weight, &items[i].profit) != 2 || items[i].weight <= 0) {
            printf("Invalid input parameters.\n");
            free(items);
            return 1;
        }
        items[i].ratio = items[i].profit / items[i].weight;
    }
    printf("\nEnter the max capacity of the knapsack: ");
    if (scanf("%f", &capacity) != 1 || capacity < 0) {
        printf("Invalid capacity.\n");
        free(items);
        return 1;
    }
    qsort(items, n, sizeof(Item), compare);
    fractionalKnapsack(items, n, capacity);
    free(items);
}