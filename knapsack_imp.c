#include <stdio.h>
#include <string.h>

#define MAXN 10
#define MAXW 100

static int memo[MAXN+1][MAXW+1];
static int val[]={1,6,10,16}, wt[]={1,2,3,5};
static int n=4, W=7;

int knapsack(int i, int w) {
    if (memo[i][w]!=-1) return memo[i][w];
    if (i==0 || w==0) return memo[i][w]=0;
    if (wt[i-1]>w) return memo[i][w]=knapsack(i-1,w);
    int take=val[i-1]+knapsack(i-1,w-wt[i-1]);
    int skip=knapsack(i-1,w);
    return memo[i][w]=(take>skip?take:skip);
}

int main(void) {
    memset(memo,-1,sizeof(memo));

    printf("Items:\n");
    for (int i=0;i<n;i++)
        printf("  Item %d: weight=%d, value=%d\n", i, wt[i], val[i]);
    printf("Capacity: %d\n\n", W);

    int result=knapsack(n,W);
    printf("Maximum value: %d\n", result);
    printf("Items selected:\n");
    int w=W;
    for (int i=n;i>0;i--) {
        if (w==0) break;
        if (memo[i][w] != memo[i-1][w]) {
            printf("  Item %d (weight=%d, value=%d)\n", i-1, wt[i-1], val[i-1]);
            w-=wt[i-1];
        }
    }
    return 0;
}
