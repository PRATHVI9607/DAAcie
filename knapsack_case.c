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
    if (memo[i][w]!=-1) return memo[i][w];
    if (i==0 || w==0) return memo[i][w]=0;
    if (wt[i-1]>w) return memo[i][w]=knapsack(i-1,w);
    int take=val[i-1]+knapsack(i-1,w-wt[i-1]);
    int skip=knapsack(i-1,w);
    return memo[i][w]=(take>skip?take:skip);
}

double measure(int _n) {
    n=_n; W=n*10;
    clock_t s=clock();
    for (int i=0;i<ITER;i++) {
        for (int j=0;j<n;j++) { wt[j]=(j*7+3)%n+1; val[j]=(j*3+5)%n+1; }
        for (int j=0;j<=n;j++) memset(memo[j],-1,(W+1)*sizeof(int));
        knapsack(n,W);
    }
    return (double)(clock()-s)/CLOCKS_PER_SEC/ITER*1000.0;
}

void analysis() {
    int sz[]={50,100,150,200,250,300}, N=6;
    printf("Knapsack (Memory Function) - Time Analysis (avg of %d runs)\n\n", ITER);
    printf("%-8s | %-12s\n","n","Time(ms)");
    printf("---------|------------\n");
    for (int i=0;i<N;i++)
        printf("%-8d | %-12.4f\n", sz[i], measure(sz[i]));
}

int main(void) { analysis(); return 0; }
