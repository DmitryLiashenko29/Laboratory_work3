#include "stack.h"
#include "sort.h"
#include <time.h>
#include "input.h"
#include <string.h>

#define INFILE "in.txt"
#define NAME_SIZE 64

int ask()
{
    while (1)
    {
        printf("Хотите продолжить [y, n]? \n");
        int c;
        do
        {
            c = getchar();
        } while (c == ' ' || c == '\t');
        if (c == '\n' || c == EOF)
        {
            printf("Ввод завершен\n");
            return 1;
        }
        int answer = c;
        int err = 0;
        while ((c = getchar()) != '\n')
        {
            if (c != ' ' && c != '\t')
            {
                err = 1;
            }
        }
        if (err == 1 ||
            (answer != 'y' && answer != 'Y' && answer != 'n' && answer != 'N'))
        {
            printf("Введите y или Y если хотите продолжить, иначе n или N\n");
            continue;
        }
        if ((answer == 'y' || answer == 'Y'))
        {
            return 2;
        }
        printf("Программа завершена\n");
        return 3;
    }
}

int main(int argc, char *argv[])
{
    srand((unsigned)time(NULL));
    int fill = 0;
    for (int i = 1; i < argc; i++)
    {
        if (strcmp(argv[i], "--file") == 0)
        {
            if (i + 1 >= argc)
            {
                fprintf(stderr, "После --file должно идти название файла\n");
                exit(1);
            }
            return print_file(argv[i + 1]);
        }
        if (strcmp(argv[i], "--fill") == 0)
        {
            fill = 1;
        }
    }
    errno = 0;

    if (fill == 1)
    {
        for (int j = 1; j <= 5; j++)
        {
            char filename[NAME_SIZE];
            snprintf(filename, sizeof(filename), "timings/little_times%d.txt", j);

            FILE *fp = fopen(filename, "w");
            if (fp == NULL)
            {
                fprintf(stderr, "Oшибка открытия: %s\n", strerror(errno));
                exit(OPEN_ERR);
            }

            fprintf(fp, "n mеrge_sort insertion_sort\n");
            for (int n = MAX; n >= STEP0; n -= get_step(n))
            {
                char filename[NAME_SIZE];
                snprintf(filename, sizeof(filename), "tests/test_%d.txt", n);
                printf("Идет обработка файла %s: ", filename);

                int problem = generate_file(filename, n);
                if (problem != OK)
                {
                    exit(problem);
                }

                Stack test;
                test.top = NULL;
                problem = load_file(filename, &test);
                if (problem != OK)
                {
                    exit(problem);
                }

                double time_merge = meashure_time(MERGE_SORT, &test);

                problem = load_file(filename, &test);
                if (problem != OK)
                {
                    exit(problem);
                }

                double time_insertion = meashure_time(INSERTION_SORT, &test);

                fprintf(fp, "%d %f %f\n", n, time_merge, time_insertion);
                clear_stack(&test);
                printf("%f %f\n", time_insertion, time_merge);
            }

            if (fclose(fp) != 0)
            {
                fprintf(stderr, "Не удалось закрыть файл: %s \n", strerror(errno));
                return CLOSE_ERR;
            }
        }
        return 0;
    }

    while (1)
    {
        Stack temp_stack;
        temp_stack.top = NULL;
        while (1)
        {
            printf("Введите последовательность чисел от %d до %d: \n",
                   INT_MIN, INT_MAX);
            int number = 0;
            int problem = 0;
            while ((problem = get_number(&number)) == OK)
            {
                push(&temp_stack, number);
            }
            if (problem == NUM_EOF)
            {
                printf("\nВвод завершен, последовательность прервана, введите снова\n");
                clear_stack(&temp_stack);
                clearerr(stdin);
                continue;
            }

            if (problem == NUM_END)
            {
                if (temp_stack.top != NULL)
                {
                    break;
                }
                printf("Стек пуст, попробуйте еще раз\n");
                continue;
            }

            switch (problem)
            {
                case NUM_RANGE:
                    fprintf(stderr,
                            "Ошибка: число вне допустимого диапазона (%d, %d)\n",
                            INT_MIN, INT_MAX);
                    break;
                case NUM_FORMAT:
                    fprintf(stderr, "Ошибка: Недопустимые символы\n");
                    break;
                case WRONG_NUM:
                    fprintf(stderr,
                            "Ошибка: Число не может начинаться с нуля\n");
                    break;
            }
            clear_stack(&temp_stack);
            int c;
            while ((c = getchar()) != '\n' && c != EOF)
                ;
        }

        Stack reverse_stack;
        reverse_stack.top = NULL;
        Stack sorted_stack;
        sorted_stack.top = NULL;

        while (temp_stack.top != NULL)
        {
            int elem = pop(&temp_stack);
            push(&reverse_stack, elem);
            push(&sorted_stack, elem);
        }

        char str[MAX];
        printf("Исходная последовательность: ");
        char *line = print_stack(&reverse_stack, str, sizeof(str));
        if (line != NULL){
            printf("%s\n", line);
        }
        else
        {
            fprintf(stderr, "Не удалось собрать строку стека\n");
        }

        printf("Сортировка методом прямого включения(вставки): ");
        insertion_sort(&sorted_stack);
        char *line2 = print_stack(&sorted_stack, str, sizeof(str));
        if (line2 != NULL){
            printf("%s\n", line2);
        }
        else
        {
            fprintf(stderr, "Не удалось собрать строку стека\n");
        }

        printf("Сортировка Слиянием: ");
        merge_sort(&sorted_stack);
        char *line3 = print_stack(&sorted_stack, str, sizeof(str));
        if (line3 != NULL){
            printf("%s\n", line3);
        }
        else
        {
            fprintf(stderr, "Не удалось собрать строку стека\n");
        }

        write_file(INFILE, &reverse_stack, "w");
        write_file(INFILE, &sorted_stack, "a");

        int a = ask();
        if (a == 1 || a == 3)
        {
            return 0;
        }
    }
}
