
#include <stdio.h>
#include "cs50_simple.h"

int main(void){
    string answer = get_string("What's your name? ");
    
    printf("Hello, %s!\n", answer);
}