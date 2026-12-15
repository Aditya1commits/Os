#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // For fork(), exec()

int main() {
    pid_t pid = fork();

    if(pid < 0){
        perror("Fork failed");
        exit(1);
    }

    if(pid == 0){
        // Child process
        char *args[] = {"./programA", NULL};
        execv(args[0], args);
        perror("execv failed");
        exit(1);
    } else {
        // Parent process
        printf("I am parent\n");
        // wait(NULL); // remove or replace with Sleep for Windows
    }

    return 0;
}
