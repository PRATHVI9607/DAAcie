#include <stdio.h>
#include <string.h>

#define N 6

static int adj[N][N], visited[N], order[N], top;

static void dfs(int u) {
    visited[u]=1;
    for (int v=0;v<N;v++)
        if (adj[u][v] && !visited[v]) dfs(v);
    order[--top]=u;
}

int main(void) {
    /* DAG: 5->2, 5->0, 4->0, 4->1, 2->3, 3->1 */
    memset(adj,0,sizeof(adj));
    adj[5][2]=adj[5][0]=1;
    adj[4][0]=adj[4][1]=1;
    adj[2][3]=adj[3][1]=1;

    printf("Edges: 5->2, 5->0, 4->0, 4->1, 2->3, 3->1\n\n");

    memset(visited,0,sizeof(visited));
    top=N;
    for (int i=0;i<N;i++)
        if (!visited[i]) dfs(i);

    printf("Topological Order: ");
    for (int i=0;i<N;i++) printf("%d ", order[i]);
    printf("\n");
    return 0;
}
