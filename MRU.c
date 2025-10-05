#include <stdio.h>

int reference_string[] = {2, 5, 2, 8, 5, 4, 1, 2, 3, 2, 6, 1, 2, 5, 9, 8};
int ref_len = 16;

int main() {
    int n;
    printf("Enter number of memory frames: ");
    scanf("%d", &n);

    int frames[n], top = 0, page_faults = 0;
    for(int i=0;i<n;i++) frames[i] = -1;

    printf("\nMRU Page Replacement:\n");

    for(int i=0;i<ref_len;i++) {
        int page = reference_string[i];
        int found = 0;

        for(int j=0;j<n;j++)
            if(frames[j] == page) { found = 1; break; }

        if(!found) {
            if(top < n) frames[top++] = page;
            else frames[n-1] = page; 
            page_faults++;
            printf("%d: Miss -> [", page);
        } else {
            printf("%d: Hit -> [", page);
        }

        for(int k=0;k<n;k++) printf("%d%s", frames[k], (k==n-1)?"": " ");
        printf("]\n");
    }

    printf("Total Page Faults (MRU): %d\n", page_faults);
    return 0;
}
