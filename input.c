#include "input.h"
#include <stdio.h>
#include <ctype.h>
#include <limits.h>
#include <stdlib.h>
#include <time.h>
#include "sort.h" 

int write_file(char *filename, Stack *pstack, char *mode)
{
    FILE *fp = fopen(filename, mode);
    if (fp == NULL)
    {
        return OPEN_ERR;
    }
    while (pstack->top != NULL)
    {
        fprintf(fp, "%d ", pop(pstack));
    }
    fprintf(fp, "\n");
    if (fclose(fp) != 0)
    {
        return CLOSE_ERR;
    }
    return OK;

}

int print_file(char *filename)
{
    FILE *fp;
    fp = fopen(filename, "r");
    if (fp == NULL)
    {
        return OPEN_ERR;
    }
    int c;
    printf("Предыдущая последовательность: ");
    while ((c = fgetc(fp)) != EOF && c != '\n')
    {
        putchar(c);
    }
    putchar('\n');

    printf("Отсортированная последовательность: ");
    while ((c = fgetc(fp)) != EOF && c != '\n')
    {
        putchar(c);
    }
    putchar('\n');
    if (fclose(fp) != 0)
    {
        return CLOSE_ERR;
    }
    return OK;
}

int get_number(int *result)
{
    int c;
    int sign = 1;
    int number = 0;
    do
    {
        c = getchar();
    } while (c == ' ' || c == '\t');
    if (c == '\n')
    {
        return NUM_END;
    }
    if (c == '0')
    {
        return WRONG_NUM;
    }
    if (c == '+' || c == '-')
    {
        if (c == '-')
        {
            sign = -1;
        }
        c = getchar();
    }

    if (!isdigit(c))
    {
        if (c == '\n')
        {
            ungetc(c, stdin);
        }
        return NUM_FORMAT;
    }

    while (isdigit(c))
    {
        int digit = c - '0';
        if ((number > (INT_MAX - digit) / 10) ||
            (number < (INT_MIN + digit) / 10))
        {
            return NUM_RANGE;
        }
        number = number * 10 + digit;
        c = getchar();
    }
    if (c != ' ' && c != '\t' && c != '\n' )
    {
        return NUM_FORMAT;
    }
    if (c == '\n')
    {
        ungetc(c, stdin);
    }
    *result = number * sign;
    return OK;
}

int generate_file(char *filename, int size)
{
    FILE *fp;
    fp = fopen(filename, "w");
    if (fp == NULL)
    {
        return OPEN_ERR;
    }
    for (int i = 0; i < size; i++)
    {
        fprintf(fp, "%d ", rand());
    }
    fprintf(fp, "\n");
    if (fclose(fp) != 0)
    {
        return CLOSE_ERR;
    }
    return OK;
}

int load_file(char *filename, Stack *pstack)
{
    FILE *fp;
    fp = fopen(filename, "r");
    if (fp == NULL)
    {
        return OPEN_ERR;
    }
    int x = 0;
    while (fscanf(fp, "%d ", &x) == 1)
    {
        push(pstack, x);
    }
    if (fclose(fp) != 0)
    {
        return CLOSE_ERR;
    }
    return OK;
}

double meashure_time(int func_number, Stack *work)
{
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC_RAW, &start);
    switch (func_number)
    {
        case INSERTION_SORT:
            insertion_sort(work);
            break;
        case MERGE_SORT:
            merge_sort(work);
            break;
    }
    clock_gettime(CLOCK_MONOTONIC_RAW, &end);
    double time = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
    clear_stack(work);
    return time;
}

int number_length(long long number)
{
    int length = (number < 0);

    do {
        ++length;
        number /= 10;
    } while (number != 0);

    return length;
}

int get_step(int n)
{
    if (n > THRESHOLD3)
    {
        return STEP3;
    }
    else if (n > THRESHOLD2)
    {
        return STEP2;
    }
    else if (n > THRESHOLD1)
    {
        return STEP1;
    }
    return STEP0;

}








