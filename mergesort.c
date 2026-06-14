#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ITER 50

static void merge(int *a, int *tmp, int l, int m, int r) {
    int i=l, j=m, k=l;
    while (i<m && j<r) tmp[k++]=(a[i]<=a[j])?a[i++]:a[j++];
    while (i<m) tmp[k++]=a[i++];
    while (j<r) tmp[k++]=a[j++];
    memcpy(a+l, tmp+l, (r-l)*sizeof(int));
}

static void msort(int *a, int *tmp, int l, int r) {
    if (r-l<=1) return;
    int m=(l+r)/2;
    msort(a,tmp,l,m); msort(a,tmp,m,r); merge(a,tmp,l,m,r);
}

void buildBest(int *a, int n)  { for(int i=0;i<n;i++) a[i]=i; }
void buildAvg(int *a, int n)   { for(int i=0;i<n;i++) a[i]=(i*7+13)%n; }
void buildWorst(int *a, int n) { for(int i=0;i<n;i++) a[i]=n-i; }

double measure(void(*build)(int*,int), int n) {
    int *a=malloc(n*sizeof(int)), *tmp=malloc(n*sizeof(int));
    clock_t s=clock();
    for (int i=0;i<ITER;i++) { build(a,n); msort(a,tmp,0,n); }
    double t=(double)(clock()-s)/CLOCKS_PER_SEC/ITER*1000.0;
    free(a); free(tmp);
    return t;
}

void analysis() {
    int sz[]={10000,50000,100000,200000,500000}, N=5;
    printf("Merge Sort - Time Analysis (avg of %d runs)\n\n", ITER);
    printf("%-10s | %-12s | %-12s | %-12s\n","n","Best(ms)","Avg(ms)","Worst(ms)");
    printf("-----------|------------|------------|------------\n");
    for (int i=0;i<N;i++)
        printf("%-10d | %-12.4f | %-12.4f | %-12.4f\n",
            sz[i], measure(buildBest,sz[i]), measure(buildAvg,sz[i]), measure(buildWorst,sz[i]));
    printf("\nBest:  sorted input     -> same O(n log n), minimal writes in merge\n");
    printf("Avg:   interleaved      -> typical O(n log n)\n");
    printf("Worst: reverse sorted   -> maximum writes in merge step\n");
    printf("Note:  all cases are O(n log n) - differences are constant factors\n");
}

int main(void) { analysis(); return 0; }
