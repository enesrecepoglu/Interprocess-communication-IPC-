#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <signal.h>

void signal_handler(int sig){
    (void) sig; // we cast it because compiler will raise a warning if we didn't
    const char msg[] = "Ahh! SIGINT!\n";
    write(1, msg, sizeof msg - 1);
}

int main(){
    char str[200];
    struct sigaction sact = {
        .sa_handler = signal_handler,
        .sa_flags = 0,
    };
    sigemptyset(&sact.sa_mask);
    if(sigaction(SIGINT, &sact, NULL) == - 1){
        perror("sigaction");
        exit(1);
    }
    printf("Enter a string: \n");
    if(fgets(str, sizeof str, stdin) == NULL){
        perror("fgets");
    }else{
        printf("You entered: %s\n",str);
    }
    return 0;
}