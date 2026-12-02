#include "stack.h"
#include "sort.h"
#include <time.h>
#include "input.h"
#include <string.h>

#define INFILE "in.txt"
#define SORTED_FILE "soted.txt"

int main(int argc, char* argv[])
{
    Stack temp_stack;
    init_stack(&temp_stack);
    while(1)
    {
        printf("Введите последовательность: \n");
        int number = 0;
        int problem;
        while((problem = get_number(&number)) == NUM_OK)
        {
            push(&temp_stack, number);
        }
        if (problem == NUM_EOF){
            printf("\nВвод завершен, последовательность прервана, введите снова\n");
            clear_stack(&temp_stack);
            clearerr(stdin);
            continue;
        }

        if (problem == NUM_EOL ){
            if (!is_empty(&temp_stack))
            {
                break;
            }
            printf("Стек пуст, попробуйте еще раз\n");
            continue;
        }

        switch(problem)
        {
            case NUM_RANGE : printf("Ошибка: число вне допустимого диапазона [%d, %d]\n", INT_MIN, INT_MAX); break;
            case NUM_FORMAT: printf("Ошибка: Недопустимые символы\n"); break;
        }
        clear_stack(&temp_stack);

        int c;
        while ((c = getchar()) != '\n' && c!= EOF);
    }
    Stack reverse_stack;
    
    init_stack(&reverse_stack);
    while (!is_empty(&temp_stack))
    {
        push(&reverse_stack, pop(&temp_stack));
    }
    FILE *fp = fopen(INFILE, "w");
    if (fp == NULL){
        printf("Ошибка открытия файла: %s \n", strerror(errno));
        exit(1);
    }
    write_file(fp, &reverse_stack);
    if (fclose(fp) != 0)
    {
        printf("Не удалось закрыть файл\n");
    }

    errno = 0;
    for (int i = 1; i < argc ; i++){
        if (strcmp(argv[i], "--file") == 0)
        {
            int fl = 0;
            if (i+1 >= argc){
                printf("После --file должно идти название файла\n");
                break;
            }
            if (argv[i+1][0] == '-' || argv[i+1][0] == '_'){
                printf("Недопустимое имя файла\n");
                break;
            }
            FILE *fp = fopen(argv[i+1], "r");
            if (fp == NULL)
            {
                printf("Ошибка открытия файла: %s \n", strerror(errno));
                break;
            } 
            print_file(fp);
            fl = 1;
            if (fclose(fp) != 0)
            {
                printf("Не удалось закрыть файл\n");
                break;
            }
            if (fl == 1)
            {
                break;
            }
        }
    }


    return 0;
   
}
