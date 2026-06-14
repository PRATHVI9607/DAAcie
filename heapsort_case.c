#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ITER 50

static void heapify(int *a, int n, int i) {
    int largest=i, l=2*i+1, r=2*i+2;
    if (l<n && a[l]>a[largest]) largest=l;
    if (r<n && a[r]>a[largest]) largest=r;
    if (largest!=i) {
        int t=a[i]; a[i]=a[largest]; a[largest]=t;
        heapify(a,n,largest);
    }
}

void heapsort(int *a, int n) {
    for (int i=n/2-1;i>=0;i--) heapify(a,n,i);
    for (int i=n-1;i>0;i--) {
        int t=a[0]; a[0]=a[i]; a[i]=t;
        heapify(a,i,0);
    }
}

double measure(int n) {
    int *a=malloc(n*sizeof(int));
    clock_t s=clock();
    for (int i=0;i<ITER;i++) {
        for (int j=0;j<n;j++) a[j]=(j*7+13)%n;
        heapsort(a,n);
    }
    double t=(double)(clock()-s)/CLOCKS_PER_SEC/ITER*1000.0;
    free(a);
    return t;
}

void analysis() {
    int sz[]={10000,50000,100000,200000,500000}, N=5;
    printf("Heap Sort - Time Analysis (avg of %d runs)\n\n", ITER);
    printf("%-10s | %-12s\n","n","Time(ms)");
    printf("-----------|------------\n");
    for (int i=0;i<N;i++)
        printf("%-10d | %-12.4f\n", sz[i], measure(sz[i]));
}

int main(void) { analysis(); return 0; }
