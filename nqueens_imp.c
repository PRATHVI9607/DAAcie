#include <stdio.h>
#include <string.h>

#define N 6

static int col[N], diag1[2*N], diag2[2*N], board[N];
static int count;

void solve(int row) {
    if (row==N) {
        printf("Solution %d:\n", ++count);
        for (int i=0;i<N;i++) {
            for (int j=0;j<N;j++) printf(board[i]==j ? "Q " : ". ");
            printf("\n");
        }
        printf("\n");
        return;
    }
    for (int c=0;c<N;c++) {
        if (!col[c] && !diag1[row-c+N] && !diag2[row+c]) {
            col[c]=diag1[row-c+N]=diag2[row+c]=1;
            board[row]=c;
            solve(row+1);
            col[c]=diag1[row-c+N]=diag2[row+c]=0;
        }
    }
}

int main(void) {
    printf("N-Queens for N=%d\n\n", N);
    solve(0);
    printf("Total solutions: %d\n", count);
    return 0;
}
