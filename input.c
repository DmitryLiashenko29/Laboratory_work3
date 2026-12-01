#include <stdio.h>
#include "stack.h"
#include <ctype.h>
#include <errno.h>
#include <limits.h>


int parse_sequence(char *seq, Stack *pstack)
{
    char *start = seq;
    while (1)
    {
        char *end;
        while(isspace((unsigned char)*start))
        {
            start++;
        }
        if (*start == '\0'){
            return 0;
        }
        errno = 0;
        Data number = strtol(start, &end, 10);
        if (errno == ERANGE || (number < INT_MIN) || (number > INT_MAX)){
            return 1;
        }
        if (start == end){
            return 2;
        }
        if (*end != '\0' && !isspace((unsigned char)*end)){
            return 3;
        }
        push(pstack, number);
        start = end;
    }
}

void write_file(FILE *fp, Stack *pstack)
{
    while (!is_empty(pstack)){
        fprintf(fp, "%d ", pop(pstack));
    }
}

void print_file(FILE *fp, Stack *pstack){
    Data num;
    while(fscanf(fp, "%d ", &num) == 1){
        printf("%d ", num);
    }
}



