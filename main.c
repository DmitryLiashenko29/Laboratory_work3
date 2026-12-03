#include "stack.h"
#include "sort.h"
#include <time.h>
#include "input.h"
#include <string.h>

#define INFILE "in.txt"
#define SORTED_FILE "sorted.txt"

int main(int argc, char* argv[])
{
    Stack temp_stack;
    init_stack(&temp_stack);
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
    }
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
    int result;
    result = write_file(INFILE, &reverse_stack);
    write_file(SORTED_FILE, &sorted_stack);
   
    


    return 0;
   
}
