#include "input.h"

void write_file(FILE *fp, Stack *pstack)
{
    while (!is_empty(pstack)){
        fprintf(fp, "%d ", pop(pstack));
    }
    printf("\n");
}

void print_file(FILE *fp){
    Data num;
    while(fscanf(fp, "%d ", &num) == 1){
        printf("%d ", num);
    }
    printf("\n");
}

int get_number(int *result)
{
    int c;
    int sign = 1;
    Data number = 0;
    do{
        c = getchar();
    } while (c == ' ' || c == '\t');

    if (c == EOF){
        return NUM_EOF;
    }
    if (c == '\n'){
        return NUM_EOL;
    }
    if (c == '+' || c == '-'){
        if (c == '-' ){
            sign = -1;
        }
        c = getchar();
    }
    
    if (!isdigit(c)){
        if (c == '\n'){
            ungetc(c, stdin);
        }
        return NUM_FORMAT;
    }

    while(isdigit(c)){
        int digit = c - '0';
        if ((number > (INT_MAX - digit)/10) || (number < (INT_MIN + digit) /10))
        {
            return NUM_RANGE;
        }
        number = number * 10 + digit;
        c = getchar();
    }
    if (c != ' ' && c != '\t' && c != '\n' && c != EOF)
    {
        return NUM_FORMAT;
    }
    if (c == '\n'){
        ungetc(c, stdin);
    }
    *result = number * sign;
    return NUM_OK;
}



