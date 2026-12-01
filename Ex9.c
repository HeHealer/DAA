//0/1 Kanpsack Using Branch and Bound:
#include <stdio.h>
#include <stdlib.h>
#define MAXN 40
typedef unsigned long long u64;
typedef struct { int level, profit, weight; double bound; u64 mask; } Node;
int n, W, wt[MAXN], val[MAXN], id[MAXN];
Node *heap = NULL;
int hsize = 0, hcap = 0;
double bound(int level, int weight, int profit) {
    double b = profit;
    int w = weight, i;
    for (i = level; i < n; i++) {
        if (w + wt[i] <= W) { w += wt[i]; b += val[i]; }
        else { b += (double)(W - w) * val[i] / wt[i]; break; }
    }
    return b;
}
void push(Node x) {
    int i, p;
    if (hsize == hcap) {
        hcap = hcap ? hcap * 2 : 1024;
        heap = (Node *)realloc(heap, hcap * sizeof(Node));
        if (!heap) { printf("Out of memory\n"); exit(1); }
    }
    i = hsize++;
    while (i > 0) {
        p = (i - 1) / 2;
        if (heap[p].bound >= x.bound) break;
        heap[i] = heap[p];
        i = p;
    }
    heap[i] = x;
}
Node pop(void) {
    Node top = heap[0], last = heap[--hsize];
    int i = 0, c;
    for (;;) {
        c = 2 * i + 1;
        if (c >= hsize) break;
        if (c + 1 < hsize && heap[c + 1].bound > heap[c].bound) c++;
        if (heap[c].bound <= last.bound) break;
        heap[i] = heap[c];
        i = c;
    }
    if (hsize > 0) heap[i] = last;
    return top;
}
int main(void) {
    int i, j, tw, tv, ti, best = 0, totalW = 0;
    long nodes = 1;
    u64 bestMask = 0;
    Node r, u, c, d;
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
        id[i] = i;
    }
    printf("Enter knapsack capacity: ");
    if (scanf("%d", &W) != 1 || W < 1) {
        printf("Invalid capacity.\n");
        return 1;
    }
    for (i = 1; i < n; i++) {
        tw = wt[i]; tv = val[i]; ti = id[i];
        j = i - 1;
        while (j >= 0 && val[j] * tw < tv * wt[j]) {
            wt[j + 1] = wt[j]; val[j + 1] = val[j]; id[j + 1] = id[j];
            j--;
        }
        wt[j + 1] = tw; val[j + 1] = tv; id[j + 1] = ti;
    }
    r.level = 0; r.profit = 0; r.weight = 0; r.mask = 0;
    r.bound = bound(0, 0, 0);
    push(r);
    while (hsize > 0) {
        u = pop();
        if (u.bound <= best || u.level == n) continue;
        i = u.level;
        if (u.weight + wt[i] <= W) {
            c.level = i + 1; c.weight = u.weight + wt[i];
            c.profit = u.profit + val[i]; c.mask = u.mask | (1ULL << i);
            nodes++;
            if (c.profit > best) { best = c.profit; bestMask = c.mask; }
            c.bound = bound(c.level, c.weight, c.profit);
            if (c.bound > best) push(c);
        }
        d.level = i + 1; d.weight = u.weight; d.profit = u.profit; d.mask = u.mask;
        nodes++;
        d.bound = bound(d.level, d.weight, d.profit);
        if (d.bound > best) push(d);
    }
    printf("\nItems selected:\n");
    for (i = 0; i < n; i++)
        if (bestMask & (1ULL << i)) {
            printf("Item %d (weight %d, value %d)\n", id[i] + 1, wt[i], val[i]);
            totalW += wt[i];
        }
    printf("\nTotal weight = %d\nMaximum value = %d\nNodes generated = %ld\n", totalW, best, nodes);
    free(heap);
    return 0;
}

//0/1 Knapsack Using Backtracking:
#include <stdio.h>
#define MAXN 40
int n, W, wt[MAXN], val[MAXN], best = 0, bestSel[MAXN], sel[MAXN];
long nodes = 0;
void backtrack(int i, int w, int p) {
    int k;
    nodes++;
    if (i == n) {
        if (p > best) {
            best = p;
            for (k = 0; k < n; k++) bestSel[k] = sel[k];
        }
        return;
    }
    if (w + wt[i] <= W) {
        sel[i] = 1;
        backtrack(i + 1, w + wt[i], p + val[i]);
        sel[i] = 0;
    }
    backtrack(i + 1, w, p);
}
int main(void) {
    int i, totalW = 0;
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
        sel[i] = 0;
    }
    printf("Enter knapsack capacity: ");
    if (scanf("%d", &W) != 1 || W < 1) {
        printf("Invalid capacity.\n");
        return 1;
    }
    backtrack(0, 0, 0);
    printf("\nItems selected:\n");
    for (i = 0; i < n; i++)
        if (bestSel[i]) {
            printf("Item %d (weight %d, value %d)\n", i + 1, wt[i], val[i]);
            totalW += wt[i];
        }
    printf("\nTotal weight = %d\nMaximum value = %d\nNodes explored = %ld\n", totalW, best, nodes);
    return 0;
}