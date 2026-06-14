#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ITER 50
#define M    8

static void buildShift(const char *pat, int shift[256]) {
    for (int c=0;c<256;c++) shift[c]=M;
    for (int i=0;i<M-1;i++) shift[(unsigned char)pat[i]]=M-1-i;
}

int horspool(const char *text, int n, const char *pat) {
    int shift[256]; buildShift(pat,shift);
    int i=M-1, cnt=0;
    while (i<n) {
        int j=M-1, k=i;
        while (j>=0 && text[k]==pat[j]) { j--; k--; }
        if (j<0) cnt++;
        i+=shift[(unsigned char)text[i]];
    }
    return cnt;
}

double measure(int n) {
    char *text=malloc(n+1), pat[M+1];
    for (int i=0;i<n;i++) text[i]='a'+i%4;
    text[n]='\0';
    for (int i=0;i<M;i++) pat[i]='a'+i%4;
    pat[M]='\0';
    clock_t s=clock();
    int r=0;
    for (int i=0;i<ITER;i++) r+=horspool(text,n,pat);
    (void)r;
    double t=(double)(clock()-s)/CLOCKS_PER_SEC/ITER*1000.0;
    free(text);
    return t;
}

void analysis() {
    int sz[]={10000,50000,100000,200000,500000}, N=5;
    printf("Horspool's Algorithm - Time Analysis (avg of %d runs)\n\n", ITER);
    printf("%-10s | %-12s\n","n","Time(ms)");
    printf("-----------|------------\n");
    for (int i=0;i<N;i++)
        printf("%-10d | %-12.4f\n", sz[i], measure(sz[i]));
}

int main(void) { analysis(); return 0; }
