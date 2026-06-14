#include <stdio.h>
#include <time.h>

#define ITER 50
#define MAXN 310

static int dist[MAXN][MAXN];

void floydWarshall(int n) {
    for (int k=0;k<n;k++)
        for (int i=0;i<n;i++)
            for (int j=0;j<n;j++)
                if (dist[i][k]+dist[k][j] < dist[i][j])
                    dist[i][j]=dist[i][k]+dist[k][j];
}

void buildBest(int n) {
    /* All weights = 1 -> d[i][k]+d[k][j] >= d[i][j], update rarely fires */
    for (int i=0;i<n;i++) for (int j=0;j<n;j++) dist[i][j]=(i==j)?0:1;
}
void buildAvg(int n) {
    /* Complete graph, varied weights */
    for (int i=0;i<n;i++) for (int j=0;j<n;j++) dist[i][j]=(i==j)?0:(i*7+j*3)%n+1;
}
void buildWorst(int n) {
    /* Star graph: all paths go through hub 0 -> many updates at k=0 pass */
    for (int i=0;i<n;i++) for (int j=0;j<n;j++) {
        if (i==j) dist[i][j]=0;
        else if (i==0||j==0) dist[i][j]=1;
        else dist[i][j]=n*n;
    }
}

double measure(void(*build)(int), int n) {
    clock_t s=clock();
    for (int i=0;i<ITER;i++) { build(n); floydWarshall(n); }
    return (double)(clock()-s)/CLOCKS_PER_SEC/ITER*1000.0;
}

void analysis() {
    int sz[]={50,100,150,200,250,300}, N=6;
    printf("Floyd-Warshall - Time Analysis (avg of %d runs)\n\n", ITER);
    printf("%-8s | %-12s | %-12s | %-12s\n","n","Best(ms)","Avg(ms)","Worst(ms)");
    printf("---------|------------|------------|------------\n");
    for (int i=0;i<N;i++) {
        int n=sz[i];
        double tb=measure(buildBest,n), ta=measure(buildAvg,n), tw=measure(buildWorst,n);
        printf("%-8d | %-12.4f | %-12.4f | %-12.4f\n", n, tb, ta, tw);
    }
    printf("\nBest:  all weights=1    -> update condition rarely true\n");
    printf("Avg:   varied weights   -> moderate updates\n");
    printf("Worst: star graph       -> ~n^2 updates fire at k=0 pass\n");
    printf("Note:  O(n^3) in all cases\n");
}

int main(void) { analysis(); return 0; }
