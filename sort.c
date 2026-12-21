#include "stack.h"
#include <stdbool.h>

static void merge(Stack *pstack1, Stack *pstack2, Stack *merge_stack);
static void split_stack(Stack *pstack, Stack *left_stack, Stack *right_stack);

void insertion_sort(Stack *main)
{
    Stack sorted;
    sorted.top = NULL;
    Stack temp;
    temp.top = NULL;
    while (main->top != NULL)
    {
        int main_elem = pop(main);
        while (sorted.top != NULL)
        {
            int sorted_elem = pop(&sorted);
            if (sorted_elem <= main_elem)
            {
                push(&sorted, sorted_elem);
                break;
            }
            push(&temp, sorted_elem);
        }
        push(&sorted, main_elem);

        while (temp.top != NULL)
        {
            push(&sorted, pop(&temp));
        }
    }
    while (sorted.top != NULL)
    {
        push(main, pop(&sorted));
    }
}

void merge(Stack *sorted1, Stack *sorted2, Stack *merge_stack)
{
    Stack temp;
    temp.top = NULL;
    while (sorted1->top != NULL && sorted2->top != NULL)
    {
        int elem1 = pop(sorted1);
        int elem2 = pop(sorted2);
        if (elem1 <= elem2)
        {
            push(&temp, elem1);
            push(sorted2, elem2);
        }
        else
        {
            push(&temp, elem2);
            push(sorted1, elem1);
        }
    }

    while (sorted1->top != NULL)
    {
        push(&temp, pop(sorted1));
    }

    while (sorted2->top != NULL)
    {
        push(&temp, pop(sorted2));
    }

    while (temp.top != NULL)
    {
        push(merge_stack, pop(&temp));
    }
}

void split_stack(Stack *pstack, Stack *left_stack, Stack *right_stack)
{
    while (pstack->top != NULL)
    {
        push(left_stack, pop(pstack));
        if (pstack->top != NULL)
        {
            push(right_stack, pop(pstack));
        }
    }
}

void merge_sort(Stack *pstack)
{
    if (pstack->top == NULL)
    {
        return;
    }
    int x = pop(pstack);
    bool empty = (pstack->top == NULL);
    push(pstack, x);
    if (empty)
    {
        return;
    }

    Stack left_stack;
    left_stack.top = NULL;
    Stack right_stack;
    right_stack.top = NULL;

    split_stack(pstack, &left_stack, &right_stack);

    merge_sort(&left_stack);
    merge_sort(&right_stack);

    merge(&left_stack, &right_stack, pstack);
}