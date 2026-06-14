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

double measure(const char *text, int n, const char *pat) {
    clock_t s=clock();
    int r=0;
    for (int i=0;i<ITER;i++) r+=horspool(text,n,pat);
    (void)r;
    return (double)(clock()-s)/CLOCKS_PER_SEC/ITER*1000.0;
}

void analysis() {
    int sz[]={10000,50000,100000,200000,500000}, N=5;
    char patB[M+1], patA[M+1], patW[M+1];

    memset(patB,'a',M); patB[M]='\0';
    for (int j=0;j<M;j++) patA[j]='a'+j%4;
    patA[M]='\0';
    memset(patW,'a',M); patW[M]='\0';

    printf("Horspool's Algorithm - Time Analysis (avg of %d runs)\n\n", ITER);
    printf("%-10s | %-12s | %-12s | %-12s\n","n","Best(ms)","Avg(ms)","Worst(ms)");
    printf("-----------|------------|------------|------------\n");

    for (int i=0;i<N;i++) {
        int n=sz[i];
        char *textB=malloc(n+1), *textA=malloc(n+1), *textW=malloc(n+1);
        memset(textB,'b',n); textB[n]='\0';
        for (int j=0;j<n;j++) textA[j]='a'+j%4;
        textA[n]='\0';
        memset(textW,'a',n); textW[n]='\0';

        double tb=measure(textB,n,patB), ta=measure(textA,n,patA), tw=measure(textW,n,patW);
        printf("%-10d | %-12.4f | %-12.4f | %-12.4f\n", n, tb, ta, tw);

        free(textB); free(textA); free(textW);
    }
    printf("\nBest:  text='b'^n, pat='a'^m  -> shift=m every window, O(n/m)\n");
    printf("Avg:   cycling text and pat   -> moderate shifts\n");
    printf("Worst: text='a'^n, pat='a'^m  -> shift=1, m comparisons/window, O(nm)\n");
}

int main(void) { analysis(); return 0; }
