#include "stack.h"
#include "sort.h"
#include <time.h>
#include "input.h"
#include <string.h>

#define INFILE "in.txt"
#define SORTED_FILE "sorted.txt"
#define NAME_SIZE 64

int ask()
{
    while(1)
    {
        printf("Хотите продолжить [y, n]? \n");
        int c;
        do{ 
            c = getchar();
        }
        while(c  == ' ' || c == '\t');
        if (c == '\n' || c == EOF){
            printf("Ввод завершен\n");
            return 1;
        }
        int answer = c;
        int err = 0;
        while((c = getchar()) != '\n')
        {
            if (c != ' ' && c != '\t'){
                err = 1;
            }
        }
        if (err == 1 || (answer != 'y' && answer != 'Y' && answer!='n' && answer!= 'N')){
            printf("Введите y или Y если хотите продолжить, иначе n или N\n");
            continue;
        }
        if ((answer == 'y' || answer == 'Y')){
            return 2;
        }
        printf("Программа завершена\n");
        return 3;
    }
}

int main(int argc, char* argv[])
{
    srand((unsigned)time(NULL));
    int fill = 0;
    for (int i = 1; i < argc ; i++){
        if (strcmp(argv[i], "--file") == 0)
        {
            if (i+1 >= argc){
                fprintf(stderr, "После --file должно идти название файла\n");
                exit(1);
            }
            if (argv[i+1][0] == '-'){
                fprintf(stderr, "Недопустимое имя файла\n");
                exit(2);
            }
            printf("Предыдущая последовательность: ");
            int error = print_file(argv[i+1]);
            if (error == OPEN_ERR){
                printf("Предыдущей последовательности нет, файл пуст\n");
            }
            if (error == CLOSE_ERR){
                exit(CLOSE_ERR);
            }
            break;
        }
        if (strcmp(argv[i], "--fill") == 0){
            fill = 1;
        }
    }
    errno = 0;

    if (fill == 1)
    {
        for(int j = 1; j <= 5; j++)
        {
            char filename[NAME_SIZE];
            snprintf(filename, sizeof(filename), "times%d.txt", j);
            FILE *fp = fopen(filename, "w");
            if (fp == NULL)
            {
                fprintf(stderr, "Oшибка открытия: %s\n", strerror(errno));
                exit(OPEN_ERR);
            }
            fprintf(fp, "n mеrge_sort insertion_sort\n");
            for (int n = MAX; n >= STEP1; n -= get_step(n))
            {
                char filename[NAME_SIZE];
                snprintf(filename, sizeof(filename), "tests/test_%d.txt", n);
                printf("Идет обработка файла %s: ", filename);
                int problem = generate_file(filename, n);
                if (problem != OK) {
                    exit(problem);
                }
                Stack test; 
                init_stack (&test);
                problem = load_file(filename, &test);
                if (problem != OK){
                    exit(problem);
                } 

                double time_merge = meashure_time(MERGE_SORT, &test);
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
        init_stack(&temp_stack);
        while(1)
        {
            printf("Введите последовательность чисел от %d до %d: \n", INT_MIN, INT_MAX);
            int number = 0;
            int problem = 0;
            while((problem = get_number(&number)) == OK)
            {
                push(&temp_stack, number);
            }
            if (problem == NUM_EOF){
                printf("\nВвод завершен, последовательность прервана, введите снова\n");
                clear_stack(&temp_stack);
                clearerr(stdin);
                continue;
            }

            if (problem == NUM_END){
                if (!is_empty(&temp_stack))
                {
                    break;
                }
                printf("Стек пуст, попробуйте еще раз\n");
                continue;
            }

            switch(problem)
            {
                case NUM_RANGE : fprintf(stderr, "Ошибка: число вне допустимого диапазона (%d, %d)\n", INT_MIN, INT_MAX); break;
                case NUM_FORMAT: fprintf(stderr, "Ошибка: Недопустимые символы\n"); break;
                case WRONG_NUM: fprintf (stderr, "Ошибка: Число не может начинаться с нуля\n"); break;
            }
            clear_stack(&temp_stack);

            int c;
            while ((c = getchar()) != '\n' && c!= EOF);
        }


        Stack reverse_stack;
        init_stack(&reverse_stack);
        Stack sorted_stack;
        init_stack(&sorted_stack);
        

        while (!is_empty(&temp_stack))
        {
            push(&reverse_stack, pop(&temp_stack));
        }
        copy_stack(&reverse_stack, &sorted_stack);

        printf("Исходная последовательность: ");
        print_stack(&reverse_stack);
        printf("\n");
        printf("Сортировка методом прямого включения(вставки): ");
        insertion_sort(&sorted_stack);
        print_stack(&sorted_stack);
        printf("\n");
        printf("Сортировка Слиянием: ");
        merge_sort(&sorted_stack);
        print_stack(&sorted_stack);
        printf("\n");

        write_file(INFILE, &reverse_stack);
        write_file(SORTED_FILE, &sorted_stack);

        int a = ask();
        if (a == 1 || a == 3)
        {
            return 0;
        }
    }
}
