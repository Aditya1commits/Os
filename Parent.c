#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
void sortArray(int arr[], int n) {
    // Simple bubble sort
    for(int i=0;i<n-1;i++){
        for(int j=0;j<n-i-1;j++){
            if(arr[j]>arr[j+1]){
                int temp=arr[j];
                arr[j]=arr[j+1];
                arr[j+1]=temp;
            }
        }
    }
}

int main() {
    int n;
    printf("Enter number of elements: ");
    scanf("%d",&n);

    int arr[n];
    printf("Enter array elements: ");
    for(int i=0;i<n;i++) scanf("%d",&arr[i]);

    pid_t pid = fork();

    if(pid < 0) {
        perror("Fork failed");
        exit(1);
    }

    if(pid == 0) {
        // Child process
        char *args[n+2]; // array elements as strings + NULL
        char buffer[20];

        for(int i=0;i<n;i++){
            sprintf(buffer,"%d",arr[i]);
            args[i] = strdup(buffer);
        }
        args[n] = NULL;

        // Exec binary_search program
        execve("./binary_search", args, NULL);
        perror("execve failed");
        exit(1);
    } else {
        // Parent process
        sortArray(arr,n);
        printf("Parent sorted array: ");
        for(int i=0;i<n;i++) printf("%d ",arr[i]);
        printf("\n");
        wait(NULL);
    }

    return 0;
}
