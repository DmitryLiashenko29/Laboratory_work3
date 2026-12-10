#include "input.h"
#include <time.h>

int write_file(char *filename, Stack *pstack, char *mode)
{
    FILE *fp = fopen(filename, mode);
    if (fp == NULL)
    {
        fprintf(stderr, "Ошибка открытия файла: %s \n", strerror(errno));
        return OPEN_ERR;
    }
    while (pstack->top != NULL)
    {
        fprintf(fp, "%d ", pop(pstack));
    }
    fprintf(fp, "\n");
    if (fclose(fp) != 0)
    {
        fprintf(stderr, "Не удалось закрыть файл: %s \n", strerror(errno));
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
        fprintf(stderr, "Ошибка открытия файла: %s \n", strerror(errno));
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
        fprintf(stderr, "Не удалось закрыть файл: %s \n", strerror(errno));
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
    if (c == EOF)
    {
        return NUM_EOF;
    }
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
    if (c != ' ' && c != '\t' && c != '\n' && c != EOF)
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
        fprintf(stderr, "Не удалось открыть файл: %s \n", strerror(errno));
        return OPEN_ERR;
    }
    for (int i = 0; i < size; i++)
    {
        fprintf(fp, "%d ", rand());
    }
    fprintf(fp, "\n");
    if (fclose(fp) != 0)
    {
        fprintf(stderr, "Не удалось закрыть файл: %s \n", strerror(errno));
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
        fprintf(stderr, "Не удалось открыть файл: %s \n", strerror(errno));
        return OPEN_ERR;
    }
    int x;
    while (fscanf(fp, "%d ", &x) == 1)
    {
        push(pstack, x);
    }
    if (fclose(fp) != 0)
    {
        fprintf(stderr, "Не удалось закрыть файл: %s \n", strerror(errno));
        return CLOSE_ERR;
    }
    return OK;
}

double meashure_time(int func_number, Stack *work)
{
    clock_t start = clock();
    switch (func_number)
    {
        case INSERTION_SORT:
            insertion_sort(work);
            break;
        case MERGE_SORT:
            merge_sort(work);
            break;
    }
    clock_t end = clock();
    double time = (double)(end - start) / CLOCKS_PER_SEC;
    clear_stack(work);
    return time;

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








