#include <stdio.h>
#include <stdlib.h>
#include <signal.h>

int count = 0; // global variable
int lucky_num; //might cause undefined behaviour because other threads can
                // change it while execution
void sigint_handler(int signum){

    
    signal(SIGINT, sigint_handler);

    (void)signum;

    count++;

    printf("\nCurrent count: %d\n", count);

    if(count == lucky_num){
        printf("Exiting....\n");
        exit(0);
    }
}
int main(){

    printf("Enter a lucky number: ");
    scanf("%d",&lucky_num);
    signal(SIGINT, sigint_handler);
    printf("Hit Ctrl+c....\n");
    for(;;);
}