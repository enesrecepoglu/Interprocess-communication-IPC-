#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(void){
    pid_t pid;
    int rv;

    switch(pid = fork()){
        case -1:
            perror("fork");
            exit(1);

        case 0:
            printf("CHILD: This the child process!\n");
            printf("CHILD: My PID is %d\n", getpid());
            printf("CHILD: My parent's PID: %d\n", getppid());
            printf("CHILD: Enter my exit status: ");

            scanf("%d", &rv);
            printf("CHILD: I'm outta here!\n");
            exit(rv);

        default:
            printf("PARENT: this parent process!\n");
            printf("PARENT: My PID's %d\n", getpid());
            printf("PARENT: My child's PID is %d\n", pid);
            printf("PARENT: Now, I'm waiting for my child to exit...\n");
            wait(&rv);
            printf("PARENT: My child's exit status is %d\n", WEXITSTATUS(rv));
            printf("PARENT: I'm outta here!\n");
    }
    return 0;
}