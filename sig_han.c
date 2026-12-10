#include <stdio.h>
#include <signal.h>

int main(){
    char str[1024];

    signal(SIGINT, SIG_IGN);
    printf("Hitting ^C\n");
    fgets(str, sizeof str, stdin);
}