#include <stdio.h>
#include <string.h>

int main(){
    char str[] = "hello world or goodbye world because of AI:>";
    const char *delimiter = " ";

    char *token = strtok(str, delimiter);
    while(token != NULL){
        printf("%s\n",token);
        // strtok function remember where it stopped before
        token = strtok(NULL, delimiter);
    }
    return 0; 
}