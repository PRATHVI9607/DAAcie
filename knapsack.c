#include <stdio.h>
#include <string.h>
#include <time.h>

#define ITER 50
#define MAXN 310
#define MAXW 3100

static int memo[MAXN+1][MAXW+1];
static int val[MAXN], wt[MAXN];
static int n, W;

int knapsack(int i, int w) {
    if (i==0 || w==0) return 0;
    if (memo[i][w]!=-1) return memo[i][w];
    if (wt[i-1]>w) return memo[i][w]=knapsack(i-1,w);
    int take=val[i-1]+knapsack(i-1,w-wt[i-1]);
    int skip=knapsack(i-1,w);
    return memo[i][w]=(take>skip?take:skip);
}

void buildBest(int _n) {
    n=_n; W=n*10;
    /* All weights > W -> every item skipped, O(n) recursion */
    for (int i=0;i<n;i++) { wt[i]=W+1; val[i]=1; }
}
void buildAvg(int _n) {
    n=_n; W=n*10;
    /* Mixed weights - partial memo table filled */
    for (int i=0;i<n;i++) { wt[i]=(i*7+3)%n+1; val[i]=(i*3+5)%n+1; }
}
void buildWorst(int _n) {
    n=_n; W=n*10;
    /* All weights = 1 -> all items fit, full O(nW) memo table filled */
    for (int i=0;i<n;i++) { wt[i]=1; val[i]=i+1; }
}

double measure(void(*build)(int), int _n) {
    clock_t s=clock();
    for (int i=0;i<ITER;i++) {
        build(_n);
        for (int j=0;j<=n;j++) memset(memo[j],-1,(W+1)*sizeof(int));
        knapsack(n,W);
    }
    return (double)(clock()-s)/CLOCKS_PER_SEC/ITER*1000.0;
}

void analysis() {
    int sz[]={50,100,150,200,250,300}, N=6;
    printf("Knapsack (Memory Function) - Time Analysis (avg of %d runs)\n\n", ITER);
    printf("%-8s | %-12s | %-12s | %-12s\n","n","Best(ms)","Avg(ms)","Worst(ms)");
    printf("---------|------------|------------|------------\n");
    for (int i=0;i<N;i++) {
        int n=sz[i];
        double tb=measure(buildBest,n), ta=measure(buildAvg,n), tw=measure(buildWorst,n);
        printf("%-8d | %-12.4f | %-12.4f | %-12.4f\n", n, tb, ta, tw);
    }
    printf("\nBest:  all weights>W  -> no item fits, O(n) memo states\n");
    printf("Avg:   varied weights -> partial O(nW) memo table filled\n");
    printf("Worst: all weights=1  -> full O(nW) memo table filled\n");
}

int main(void) { analysis(); return 0; }
