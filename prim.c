#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ITER 100
#define INF  1000000

void prim(int *g, int n) {
    int *key=malloc(n*sizeof(int)), *inMST=calloc(n,sizeof(int));
    for (int i=0;i<n;i++) key[i]=INF;
    key[0]=0;
    for (int i=0;i<n;i++) {
        int u=-1;
        for (int v=0;v<n;v++) if(!inMST[v]&&(u==-1||key[v]<key[u])) u=v;
        inMST[u]=1;
        for (int v=0;v<n;v++)
            if (!inMST[v]&&g[u*n+v]!=INF&&g[u*n+v]<key[v])
                key[v]=g[u*n+v];
    }
    free(key); free(inMST);
}

void buildBest(int *g, int n) {
    /* Chain graph - few key updates */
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
    /* Complete graph - maximum key updates */
    for (int i=0;i<n;i++) for (int j=0;j<n;j++)
        g[i*n+j]=(i==j)?0:(i*7+j*3)%n+1;
}

double measure(void(*build)(int*,int), int n) {
    int *g=malloc(n*n*sizeof(int));
    build(g,n);
    clock_t s=clock();
    for (int i=0;i<ITER;i++) prim(g,n);
    double t=(double)(clock()-s)/CLOCKS_PER_SEC/ITER*1000.0;
    free(g);
    return t;
}

void analysis() {
    int sz[]={100,200,300,400,500,600}, N=6;
    printf("Prim's Algorithm - Time Analysis (avg of %d runs)\n\n", ITER);
    printf("%-8s | %-12s | %-12s | %-12s\n","n","Best(ms)","Avg(ms)","Worst(ms)");
    printf("---------|------------|------------|------------\n");
    for (int i=0;i<N;i++)
        printf("%-8d | %-12.4f | %-12.4f | %-12.4f\n",
            sz[i], measure(buildBest,sz[i]), measure(buildAvg,sz[i]), measure(buildWorst,sz[i]));
    printf("\nBest:  chain graph (sparse)   -> few key updates\n");
    printf("Avg:   ~2/3 density           -> moderate key updates\n");
    printf("Worst: complete graph (dense)  -> maximum key updates, O(n^2)\n");
}

int main(void) { analysis(); return 0; }
