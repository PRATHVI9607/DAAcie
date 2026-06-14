#include <stdio.h>
#include <string.h>
#include <time.h>

#define ITER 100
#define MAXN 601

static int adj[MAXN][MAXN], visited[MAXN], order[MAXN], top;

static void dfs(int u, int n) {
    visited[u]=1;
    for (int v=0;v<n;v++)
        if (adj[u][v] && !visited[v]) dfs(v,n);
    order[--top]=u;
}

void topoSort(int n) {
    memset(visited,0,n*sizeof(int));
    top=n;
    for (int i=0;i<n;i++)
        if (!visited[i]) dfs(i,n);
}

double measure(int n) {
    clock_t s=clock();
    for (int i=0;i<ITER;i++) {
        memset(adj,0,n*n*sizeof(int));
        for (int j=0;j<n;j++) {
            if (j+1<n) adj[j][j+1]=1;
            if (j+3<n) adj[j][j+3]=1;
        }
        topoSort(n);
    }
    return (double)(clock()-s)/CLOCKS_PER_SEC/ITER*1000.0;
}

void analysis() {
    int sz[]={100,200,300,400,500,600}, N=6;
    printf("Topological Sort (DFS) - Time Analysis (avg of %d runs)\n\n", ITER);
    printf("%-8s | %-12s\n","n","Time(ms)");
    printf("---------|------------\n");
    for (int i=0;i<N;i++)
        printf("%-8d | %-12.4f\n", sz[i], measure(sz[i]));
}

int main(void) { analysis(); return 0; }
