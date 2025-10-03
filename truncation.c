#include<stdio.h>
#include "cs50_simple.h"

int main(void){
float x = get_float("x: ");
float y = get_float("y: ");
// Use float for real numbers
float z = x / y;
// %f vai printar o float z
printf("%f\n", z);
}