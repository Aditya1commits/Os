#include <stdio.h>

int reference_string[] = {2, 5, 2, 8, 5, 4, 1, 2, 3, 2, 6, 1, 2, 5, 9, 8};
int ref_len = 16;

int main() {
    int n;
    printf("Enter number of memory frames: ");
    scanf("%d", &n);

    int frames[n], ref_bits[n], pointer = 0, page_faults = 0;
    for(int i=0;i<n;i++) { frames[i]=-1; ref_bits[i]=0; }

    printf("\nSecond Chance Page Replacement:\n");

    for(int i=0;i<ref_len;i++) {
        int page = reference_string[i];
        int found = -1;

        for(int j=0;j<n;j++)
            if(frames[j]==page){ found=j; break; }

        if(found!=-1) {
            ref_bits[found] = 1;
            printf("%d: Hit -> [", page);
        } else {
            page_faults++;
            while(ref_bits[pointer]==1){
                ref_bits[pointer]=0;
                pointer = (pointer+1)%n;
            }
            frames[pointer] = page;
            ref_bits[pointer] = 0;
            pointer = (pointer+1)%n;
            printf("%d: Miss -> [", page);
        }

        for(int k=0;k<n;k++) printf("%d%s", frames[k], (k==n-1)?"": " ");
        printf("]\n");
    }

    printf("Total Page Faults (Second Chance): %d\n", page_faults);
    return 0;
}
