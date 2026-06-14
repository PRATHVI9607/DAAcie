#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ITER 100
#define INF  1000000

void dijkstra(int *g, int n) {
    int *dist=malloc(n*sizeof(int)), *vis=calloc(n,sizeof(int));
    for (int i=0;i<n;i++) dist[i]=INF;
    dist[0]=0;
    for (int i=0;i<n;i++) {
        int u=-1;
        for (int v=0;v<n;v++) if(!vis[v]&&(u==-1||dist[v]<dist[u])) u=v;
        if (u==-1||dist[u]==INF) break;
        vis[u]=1;
        for (int v=0;v<n;v++)
            if (!vis[v]&&g[u*n+v]!=INF&&dist[u]+g[u*n+v]<dist[v])
                dist[v]=dist[u]+g[u*n+v];
    }
    free(dist); free(vis);
}

double measure(int n) {
    int *g=malloc(n*n*sizeof(int));
    for (int i=0;i<n;i++) for (int j=0;j<n;j++) {
        if (i==j) g[i*n+j]=0;
        else if ((i+j)%3!=0) g[i*n+j]=(i*7+j*3)%n+1;
        else g[i*n+j]=INF;
    }
    clock_t s=clock();
    for (int i=0;i<ITER;i++) dijkstra(g,n);
    double t=(double)(clock()-s)/CLOCKS_PER_SEC/ITER*1000.0;
    free(g);
    return t;
}

void analysis() {
    int sz[]={100,200,300,400,500,600}, N=6;
    printf("Dijkstra's Algorithm - Time Analysis (avg of %d runs)\n\n", ITER);
    printf("%-8s | %-12s\n","n","Time(ms)");
    printf("---------|------------\n");
    for (int i=0;i<N;i++)
        printf("%-8d | %-12.4f\n", sz[i], measure(sz[i]));
}

int main(void) { analysis(); return 0; }
