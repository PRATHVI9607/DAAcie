#include <stdio.h>
#include <string.h>
#include <time.h>

#define ITER 500

static int col[20], diag1[40], diag2[40];

int solveFirst(int row, int n) {
    if (row==n) return 1;
    for (int c=0;c<n;c++) {
        if (!col[c] && !diag1[row-c+n] && !diag2[row+c]) {
            col[c]=diag1[row-c+n]=diag2[row+c]=1;
            if (solveFirst(row+1,n)) return 1;
            col[c]=diag1[row-c+n]=diag2[row+c]=0;
        }
    }
    return 0;
}

int solveAll(int row, int n) {
    if (row==n) return 1;
    int cnt=0;
    for (int c=0;c<n;c++) {
        if (!col[c] && !diag1[row-c+n] && !diag2[row+c]) {
            col[c]=diag1[row-c+n]=diag2[row+c]=1;
            cnt+=solveAll(row+1,n);
            col[c]=diag1[row-c+n]=diag2[row+c]=0;
        }
    }
    return cnt;
}

double measure(int(*fn)(int,int), int n) {
    clock_t s=clock();
    for (int i=0;i<ITER;i++) {
        memset(col,0,sizeof(col));
        memset(diag1,0,sizeof(diag1));
        memset(diag2,0,sizeof(diag2));
        fn(0,n);
    }
    return (double)(clock()-s)/CLOCKS_PER_SEC/ITER*1000.0;
}

void analysis() {
    int sz[]={4,6,8,10,12,14}, N=6;
    printf("N-Queens - Time Analysis (avg of %d runs)\n\n", ITER);
    printf("%-6s | %-20s | %-20s | %-12s\n","N","First Solution(ms)","All Solutions(ms)","# Solutions");
    printf("-------|--------------------|--------------------|------------\n");
    for (int i=0;i<N;i++) {
        int n=sz[i];
        memset(col,0,sizeof(col)); memset(diag1,0,sizeof(diag1)); memset(diag2,0,sizeof(diag2));
        int total=solveAll(0,n);
        printf("%-6d | %-20.6f | %-20.6f | %-12d\n",
            n, measure(solveFirst,n), measure(solveAll,n), total);
    }
    printf("\nFirst Solution: stops at first valid placement (faster)\n");
    printf("All Solutions:  explores full backtracking tree (exponential growth)\n");
}

int main(void) { analysis(); return 0; }
