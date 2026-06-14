#include <stdio.h>

#define N   5
#define INF 9999

void prim(int g[N][N]) {
    int key[N], inMST[N]={0}, parent[N];
    for (int i=0;i<N;i++) { key[i]=INF; parent[i]=-1; }
    key[0]=0;
    for (int i=0;i<N;i++) {
        int u=-1;
        for (int v=0;v<N;v++) if(!inMST[v]&&(u==-1||key[v]<key[u])) u=v;
        inMST[u]=1;
        for (int v=0;v<N;v++)
            if (!inMST[v]&&g[u][v]!=INF&&g[u][v]<key[v]) {
                key[v]=g[u][v]; parent[v]=u;
            }
    }
    int total=0;
    printf("MST Edges:\n");
    for (int i=1;i<N;i++) {
        printf("  %d - %d  (cost %d)\n", parent[i], i, g[parent[i]][i]);
        total+=g[parent[i]][i];
    }
    printf("Total MST Cost: %d\n", total);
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
    prim(g);
    return 0;
}
