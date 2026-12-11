#include <stdio.h>
#include <stdlib.h>

char *tokenizer(char *str, const char *delimiter){

    static char *next;

    if(str != NULL){
        next = str;
    }  
    if(next == NULL){
        return NULL;
    }
    while(*next != '\0'){
        int is_first_char_delim = 0;
        //We'll loop over the delimiter char array until either '\0' or delim to find first char of words.
        for(const char *delim = delimiter; *delim != '\0'; delim++){
            if(*next == *delim){
                is_first_char_delim = 1;
                break;    
            }
        }
        if(!is_first_char_delim){
            break;
        }
        next++;
    }
    
    if(*next == '\0'){
        next = NULL;
        return NULL;
    }
    char *token = next;

    while(*next != '\0'){
        for(const char *delim = delimiter; *delim != '\0'; delim++){
            if(*next == *delim){
                *next = '\0';
                next++;
                return token;    
            }
        }
        next++;
    }

    next = NULL;
    return token;

}
int main(){
    char str[] = ",Hello,World,How,Are,You";
	
	    char *token = tokenizer(str, ",");
	
	    while (token != NULL) {
	        printf("%s\n", token);
	        token = tokenizer(NULL, ",");
	    }
	
	    return 0;
}