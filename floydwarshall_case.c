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

double measure(int n) {
    clock_t s=clock();
    for (int i=0;i<ITER;i++) {
        for (int r=0;r<n;r++) for (int c=0;c<n;c++)
            dist[r][c]=(r==c)?0:(r*7+c*3)%n+1;
        floydWarshall(n);
    }
    return (double)(clock()-s)/CLOCKS_PER_SEC/ITER*1000.0;
}

void analysis() {
    int sz[]={50,100,150,200,250,300}, N=6;
    printf("Floyd-Warshall - Time Analysis (avg of %d runs)\n\n", ITER);
    printf("%-8s | %-12s\n","n","Time(ms)");
    printf("---------|------------\n");
    for (int i=0;i<N;i++)
        printf("%-8d | %-12.4f\n", sz[i], measure(sz[i]));
}

int main(void) { analysis(); return 0; }
