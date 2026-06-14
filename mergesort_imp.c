#include <stdio.h>
#include <string.h>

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

int main(void) {
    int a[]={38,27,43,3,9,82,10,64,15,50};
    int n=10, tmp[10];
    printf("Input:  ");
    for (int i=0;i<n;i++) printf("%d ", a[i]);
    msort(a,tmp,0,n);
    printf("\nSorted: ");
    for (int i=0;i<n;i++) printf("%d ", a[i]);
    printf("\n");
    return 0;
}
