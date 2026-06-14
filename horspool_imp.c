#include <stdio.h>
#include <string.h>

static void buildShift(const char *pat, int m, int shift[256]) {
    for (int c=0;c<256;c++) shift[c]=m;
    for (int i=0;i<m-1;i++) shift[(unsigned char)pat[i]]=m-1-i;
}

void horspool(const char *text, int n, const char *pat, int m) {
    int shift[256]; buildShift(pat,m,shift);
    int i=m-1, found=0;
    while (i<n) {
        int j=m-1, k=i;
        while (j>=0 && text[k]==pat[j]) { j--; k--; }
        if (j<0) { printf("  Match at index %d\n", k+1); found++; }
        i+=shift[(unsigned char)text[i]];
    }
    if (!found) printf("  No match found\n");
    printf("Total matches: %d\n", found);
}

int main(void) {
    const char *text = "ABAAABCDABAAABCD";
    const char *pat  = "ABCD";
    int n=strlen(text), m=strlen(pat);
    printf("Text:    %s\n", text);
    printf("Pattern: %s\n\n", pat);
    horspool(text, n, pat, m);
    return 0;
}
