//Longest Common Subsequence:
/*
#include <stdio.h>
#include <string.h>
void findLCS(char X[], char Y[]) {
    int m = strlen(X);
    int n = strlen(Y);
    int c[101][101];
    char b[101][101];
    for (int i = 0; i <= m; i++) {
        c[i][0] = 0;
    }
    for (int j = 0; j <= n; j++) {
        c[0][j] = 0;
    }
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (X[i - 1] == Y[j - 1]) {
                c[i][j] = c[i - 1][j - 1] + 1;
                b[i][j] = 'D'; 
            } else if (c[i - 1][j] >= c[i][j - 1]) {
                c[i][j] = c[i - 1][j];
                b[i][j] = 'U'; 
            } else {
                c[i][j] = c[i][j - 1];
                b[i][j] = 'L'; 
            }
        }
    }
    printf("\nLength of LCS: %d\n", c[m][n]);
    printf("The LCS is: ");
    int i = m, j = n;
    char result[101];
    int index = c[m][n];
    result[index] = '\0';
    while (i > 0 && j > 0) {
        if (b[i][j] == 'D') {
            result[index - 1] = X[i - 1];
            index--;
            i--;
            j--;
        } else if (b[i][j] == 'U') {
            i--;
        } else {
            j--;
        }
    }
    printf("%s\n", result);
}
int main() {
    char X[100], Y[100];
    printf("Enter first string: ");
    scanf("%s", X);
    printf("Enter second string: ");
    scanf("%s", Y);
    findLCS(X, Y);
}
*/


#include <stdio.h>
void matrix_chain_order(int p[], int n) {
    int m[n + 1][n + 1];
    int s[n + 1][n + 1];
    int i, j, k, l, q;
    int infinity = 2147483647;
    for (i = 1; i <= n; i++) {
        m[i][i] = 0;
    }
    for (l = 2; l <= n; l++) {
        for (i = 1; i <= n - l + 1; i++) {
            j = i + l - 1;
            m[i][j] = infinity;
            for (k = i; k <= j - 1; k++) {
                q = m[i][k] + m[k + 1][j] + p[i - 1] * p[k] * p[j];
                if (q < m[i][j]) {
                    m[i][j] = q;
                    s[i][j] = k;
                }
            }
        }
    }
    printf("\nMinimum number of scalar multiplications: %d\n", m[n]);
}
int main() {
    int n;
    printf("Enter number of matrices: ");
    if (scanf("%d", &n) != 1 || n < 1) {
        printf("Invalid input.\n");
        return 1;
    }
    int p[n + 1];
    int row, col;
    printf("Enter dimensions for each matrix (Rows and Columns together):\n");
    for (int i = 1; i <= n; i++) {
        printf("Matrix A%d (rows col): ", i);
        if (scanf("%d %d", &row, &col) != 2) {
            printf("Invalid input format.\n");
            return 1;
        }
        if (i == 1) {
            p[0] = row;
            p[1] = col;
        }
        else {
            if (row != p[i - 1]) {
                printf("Error: Matrices cannot be multiplied! A%d's row (%d) must match A%d's column (%d).\n", i, row, i-1, p[i-1]);
                return 1;
            }
            p[i] = col;
        }
    }
    matrix_chain_order(p, n);
}