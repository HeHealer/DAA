// SUm Of Subset Using DP:
#include <stdio.h>
#define MAX 30
int n, target, w[MAX], x[MAX], found = 0;
void sumOfSubset(int i, int s, int rem) {
    int k, first;
    if (s == target) {
        found++;
        printf("Solution %d: { ", found);
        first = 1;
        for (k = 0; k < n; k++)
            if (x[k]) {
                printf(first ? "%d" : ", %d", w[k]);
                first = 0;
            }
        printf(" }\n");
        return;
    }
    if (i == n) return;
    if (s + rem < target) return;
    if (s > target) return;
    x[i] = 1;
    sumOfSubset(i + 1, s + w[i], rem - w[i]);
    x[i] = 0;
    sumOfSubset(i + 1, s, rem - w[i]);
}
int main(void) {
    int i, total = 0;
    printf("Enter number of elements (max %d): ", MAX);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX) {
        printf("Invalid input.\n");
        return 1;
    }
    printf("Enter %d positive integers: ", n);
    for (i = 0; i < n; i++) {
        if (scanf("%d", &w[i]) != 1 || w[i] <= 0) {
            printf("Only positive integers are allowed.\n");
            return 1;
        }
        total += w[i];
        x[i] = 0;
    }
    printf("Enter target sum: ");
    if (scanf("%d", &target) != 1) return 1;
    printf("\n");
    sumOfSubset(0, 0, total);
    if (found == 0) printf("No subset has sum %d.\n", target);
    else printf("\nTotal subsets found: %d\n", found);
    return 0;
}

//N-Queen Using DP:
#include <stdio.h>
#include <stdlib.h>
#define MAX 20
int n, col[MAX];
long solutions = 0;
int firstSol[MAX], printAll;
int isSafe(int row, int c) {
    int r;
    for (r = 0; r < row; r++)
        if (col[r] == c || abs(col[r] - c) == row - r)
            return 0;
    return 1;
}
void printBoard(int sol[]) {
    int r, c;
    for (r = 0; r < n; r++) {
        for (c = 0; c < n; c++)
            printf("%c ", sol[r] == c ? 'Q' : '.');
        printf("\n");
    }
    printf("\n");
}
void solve(int row) {
    int c;
    if (row == n) {
        solutions++;
        if (solutions == 1) {
            int i;
            for (i = 0; i < n; i++) firstSol[i] = col[i];
        }
        if (printAll) {
            printf("Solution %ld:\n", solutions);
            printBoard(col);
        }
        return;
    }
    for (c = 0; c < n; c++)
        if (isSafe(row, c)) {
            col[row] = c;
            solve(row + 1);
        }
}
int main(void) {
    printf("Enter N (1 to %d): ", MAX);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX) {
        printf("Invalid input.\n");
        return 1;
    }
    printAll = (n <= 6);
    printf("\n");
    solve(0);
    if (solutions == 0) {
        printf("No solution exists for N = %d.\n", n);
    } else {
        if (!printAll) {
            printf("First solution:\n");
            printBoard(firstSol);
        }
        printf("Total number of solutions for N = %d : %ld\n", n, solutions);
    }
    return 0;
}