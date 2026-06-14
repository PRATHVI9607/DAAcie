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

void buildBest(int n) {
    /* Linear chain: 0->1->2->...->n-1 (minimum edges) */
    memset(adj,0,sizeof(adj));
    for (int i=0;i<n-1;i++) adj[i][i+1]=1;
}
void buildAvg(int n) {
    /* Each node connects to 2 later nodes */
    memset(adj,0,sizeof(adj));
    for (int i=0;i<n;i++) {
        if (i+1<n) adj[i][i+1]=1;
        if (i+3<n) adj[i][i+3]=1;
    }
}
void buildWorst(int n) {
    /* Dense DAG: each node connects to all later nodes */
    memset(adj,0,sizeof(adj));
    for (int i=0;i<n;i++)
        for (int j=i+1;j<n;j++) adj[i][j]=1;
}

double measure(void(*build)(int), int n) {
    clock_t s=clock();
    for (int i=0;i<ITER;i++) { build(n); topoSort(n); }
    return (double)(clock()-s)/CLOCKS_PER_SEC/ITER*1000.0;
}

void analysis() {
    int sz[]={100,200,300,400,500,600}, N=6;
    printf("Topological Sort (DFS) - Time Analysis (avg of %d runs)\n\n", ITER);
    printf("%-8s | %-12s | %-12s | %-12s\n","n","Best(ms)","Avg(ms)","Worst(ms)");
    printf("---------|------------|------------|------------\n");
    for (int i=0;i<N;i++) {
        int n=sz[i];
        double tb=measure(buildBest,n), ta=measure(buildAvg,n), tw=measure(buildWorst,n);
        printf("%-8d | %-12.4f | %-12.4f | %-12.4f\n", n, tb, ta, tw);
    }
    printf("\nBest:  linear chain (n-1 edges)        -> few active DFS calls\n");
    printf("Avg:   sparse DAG (~2n edges)           -> moderate recursion\n");
    printf("Worst: complete DAG (n(n-1)/2 edges)    -> max visited checks per node\n");
    printf("Note:  adjacency matrix makes all cases O(V^2) scan\n");
}

int main(void) { analysis(); return 0; }
