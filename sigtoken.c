#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>

#define RENTERANCY_ISSUE

void handler(int sig){
    (void)sig;// To avoid compiler warning

    char x[] = "Hello, world!";
    char *token;

#ifdef RENTERANCY_ISSUE
    if((token = strtok(x, " ")) != NULL) do{
        write(1, "In handler: ", 12);
        write(1, token,  strlen(token));
        write(1, "\n", 1);
    }while((token = strtok(NULL, " ")) != NULL);
#else
    char *lasts;
    if((token = strtok_r(x, " ",lasts)) != NULL) do{
        write(1, "In handler: ", 12);
        write(1, token,  strlen(token));
        write(1, "\n", 1);
    }while((token = strtok(NULL, " ",lasts)) != NULL);
#endif

}
void tokenizer(void){
    char str[] = "The quick brown fox jumped over the lazy dogs"; 
    char *token;

    #ifdef RENTERANCY_ISSUE
    if((token = strtok(str, " ")) != NULL) do{
        write(1, "In main: ", 9);
        write(1, token,  strlen(token));
        write(1, "\n", 1);
    }while((token = strtok(NULL, " ")) != NULL);
#else
    char *lasts;
    if((token = strtok_r(str, " ",lasts)) != NULL) do{
        write(1, "In handler: ", 12);
        write(1, token,  strlen(token));
        write(1, "\n", 1);
    }while((token = strtok(NULL, " ",lasts)) != NULL);
#endif

    puts("Tokenizing done...");

}
int main(){
    struct sigaction sa ={
        .sa_handler = handler,
        .sa_flags = SA_RESTART,
    };
    sigemptyset(&sa.sa_mask);
    if(sigaction(SIGUSR1, &sa, NULL) == -1){
        perror("sigaction");
        return 1;
    }

    if(fork() == 0){
        sleep(2);
        kill(getppid(), SIGUSR1);
    }else{
        tokenizer();
    }
}