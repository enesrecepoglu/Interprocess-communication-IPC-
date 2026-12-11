#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

// assigned to 0 because it's global variable
volatile sig_atomic_t count; 
/* 
    Notice that sig_atomic_t guarentees atomic access to the object but
    but doesn't guarentee that operations will be atomic
*/
void handler(int sig){
    (void) sig;
    count = 123;
}
void increment(void){
    int next_count = count + 1;

    printf("Current Count %d, next should be %d\n", count, next_count);
    sleep(2);
    count++;
    
    if(count == next_count){
        puts("Everything is well.\n");
    }else{
        printf("%d != %d, RACE CONDITION HAPPENED!\n", 
                                    count, next_count);
    }
}

int main(){
    struct sigaction sa = {
        .sa_handler = handler,
        .sa_flags = SA_RESTART,
    };
    sigemptyset(&sa.sa_mask);
    
    /*
        Notice that sigaction() sets the instruction for signal
        handler and It DOES NOT execute the signal handler itself.
    */ 
    if(sigaction(SIGUSR1, &sa, NULL) == -1){
        perror("sigaction");
        return 1;
    }

    if(fork() == 0){
        sleep(1);
        /*
            function handler got executed when process receives
            SIGUSR1, so count will be assigned to 123.
        */
        kill(getppid(), SIGUSR1);
        // Count's value is still 0 in child process
        printf("Count value %d from child process.\n",count);
    }else{
        increment();
    }
}