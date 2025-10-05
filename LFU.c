#include <stdio.h>

int reference_string[] = {2, 5, 2, 8, 5, 4, 1, 2, 3, 2, 6, 1, 2, 5, 9, 8};
int ref_len = 16;

int main() {
    int n;
    printf("Enter number of memory frames: ");
    scanf("%d", &n);

    int frames[n], freq[n], page_faults=0;
    for(int i=0;i<n;i++){ frames[i]=-1; freq[i]=0; }

    printf("\nLFU Page Replacement:\n");

    for(int i=0;i<ref_len;i++){
        int page = reference_string[i];
        int found = -1;

        for(int j=0;j<n;j++)
            if(frames[j]==page){ found=j; break; }

        if(found!=-1){
            freq[found]++;
            printf("%d: Hit -> [", page);
        } else {
            page_faults++;
            int replace_index=0, min_freq=100000;
            for(int j=0;j<n;j++){
                if(frames[j]==-1){ replace_index=j; break; }
                if(freq[j]<min_freq){ min_freq=freq[j]; replace_index=j; }
            }
            frames[replace_index]=page;
            freq[replace_index]=1;
            printf("%d: Miss -> [", page);
        }

        for(int k=0;k<n;k++) printf("%d%s", frames[k], (k==n-1)?"": " ");
        printf("]\n");
    }

    printf("Total Page Faults (LFU): %d\n", page_faults);
    return 0;
}
