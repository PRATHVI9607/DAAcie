#include <stdio.h>

#define N   4
#define INF 9999

int dist[N][N];

void floydWarshall() {
    for (int k=0;k<N;k++)
        for (int i=0;i<N;i++)
            for (int j=0;j<N;j++)
                if (dist[i][k]+dist[k][j] < dist[i][j])
                    dist[i][j]=dist[i][k]+dist[k][j];
}

void printMatrix(const char *label) {
    printf("%s:\n     ", label);
    for (int j=0;j<N;j++) printf("%6d", j);
    printf("\n");
    for (int i=0;i<N;i++) {
        printf("  %d: ", i);
        for (int j=0;j<N;j++)
            dist[i][j]==INF ? printf("   INF") : printf("%6d", dist[i][j]);
        printf("\n");
    }
}

int main(void) {
    int g[N][N]={
        {  0,   3, INF,   7},
        {  8,   0,   2, INF},
        {  5, INF,   0,   1},
        {  2, INF, INF,   0}
    };
    for (int i=0;i<N;i++) for (int j=0;j<N;j++) dist[i][j]=g[i][j];

    printMatrix("Input Graph");
    floydWarshall();
    printf("\n");
    printMatrix("All-Pairs Shortest Distances");
    return 0;
}
