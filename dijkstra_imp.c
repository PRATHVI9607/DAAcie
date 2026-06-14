#include <stdio.h>

#define N   5
#define INF 9999

void dijkstra(int g[N][N], int src) {
    int dist[N], vis[N]={0};
    for (int i=0;i<N;i++) dist[i]=INF;
    dist[src]=0;
    for (int i=0;i<N;i++) {
        int u=-1;
        for (int v=0;v<N;v++) if(!vis[v]&&(u==-1||dist[v]<dist[u])) u=v;
        if (dist[u]==INF) break;
        vis[u]=1;
        for (int v=0;v<N;v++)
            if (!vis[v]&&g[u][v]!=INF&&dist[u]+g[u][v]<dist[v])
                dist[v]=dist[u]+g[u][v];
    }
    printf("Shortest distances from node %d:\n", src);
    for (int i=0;i<N;i++)
        printf("  Node %d: %d\n", i, dist[i]);
}

int main(void) {
    int g[N][N]={
        {  0,   4,   2, INF, INF},
        {  4,   0,   1,   5, INF},
        {  2,   1,   0,   8,  10},
        {INF,   5,   8,   0,   2},
        {INF, INF,  10,   2,   0}
    };
    printf("Graph edges: 0-1:4, 0-2:2, 1-2:1, 1-3:5, 2-3:8, 2-4:10, 3-4:2\n\n");
    dijkstra(g, 0);
    return 0;
}
