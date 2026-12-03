#include "input.h"

int write_file(char *filename, Stack *pstack)
{
    FILE *fp = fopen(filename, "w");
    if (fp == NULL)
    {
        fprintf(stderr, "Ошибка открытия файла: %s \n", strerror(errno));
        return OPEN_ERR;
    }
    while (!is_empty(pstack)){
        fprintf(fp, "%d ", pop(pstack));
    }
    fprintf(fp,"\n");
    if (fclose(fp) != 0)
    {
        fprintf(stderr, "Не удалось закрыть файл: %s \n", strerror(errno));
        return CLOSE_ERR;
    }
    return OK;
    
}

int print_file(char *filename){
    FILE *fp;
    fp = fopen(filename, "r");
    if (fp == NULL)
    {
        fprintf(stderr, "Ошибка открытия файла: %s \n", strerror(errno));
        return OPEN_ERR;
    }
    Data num;
    while(fscanf(fp, "%d ", &num) == 1){
        printf("%d ", num);
    }
    printf("\n");
    if (fclose(fp) != 0)
    {
        fprintf(stderr, "Не удалось закрыть файл: %s \n", strerror(errno));
        return CLOSE_ERR;
    }
    return OK;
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
        return NUM_END;
    }
    if (c == '0'){
        return WRONG_NUM;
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
    return OK;
}



