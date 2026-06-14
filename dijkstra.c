#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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

void buildBest(int *g, int n) {
    /* Chain graph - sparse, early termination */
    for (int i=0;i<n;i++) for (int j=0;j<n;j++)
        g[i*n+j]=(i==j)?0:(abs(i-j)==1?1:INF);
}
void buildAvg(int *g, int n) {
    /* ~2/3 density */
    for (int i=0;i<n;i++) for (int j=0;j<n;j++) {
        if (i==j) g[i*n+j]=0;
        else if ((i+j)%3!=0) g[i*n+j]=(i*7+j*3)%n+1;
        else g[i*n+j]=INF;
    }
}
void buildWorst(int *g, int n) {
    /* Complete graph - all edges present, maximum relaxations */
    for (int i=0;i<n;i++) for (int j=0;j<n;j++)
        g[i*n+j]=(i==j)?0:(i*7+j*3)%n+1;
}

double measure(void(*build)(int*,int), int n) {
    int *g=malloc(n*n*sizeof(int));
    build(g,n);
    clock_t s=clock();
    for (int i=0;i<ITER;i++) dijkstra(g,n);
    double t=(double)(clock()-s)/CLOCKS_PER_SEC/ITER*1000.0;
    free(g);
    return t;
}

void analysis() {
    int sz[]={100,200,300,400,500,600}, N=6;
    printf("Dijkstra's Algorithm - Time Analysis (avg of %d runs)\n\n", ITER);
    printf("%-8s | %-12s | %-12s | %-12s\n","n","Best(ms)","Avg(ms)","Worst(ms)");
    printf("---------|------------|------------|------------\n");
    for (int i=0;i<N;i++)
        printf("%-8d | %-12.4f | %-12.4f | %-12.4f\n",
            sz[i], measure(buildBest,sz[i]), measure(buildAvg,sz[i]), measure(buildWorst,sz[i]));
    printf("\nBest:  chain graph (sparse)   -> few relaxations, early break\n");
    printf("Avg:   ~2/3 density           -> moderate relaxations\n");
    printf("Worst: complete graph (dense)  -> max edge scans, O(n^2)\n");
}

int main(void) { analysis(); return 0; }
