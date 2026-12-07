#include "stack.h"
int push(Stack *pstack, int x)
{
    Node *p = (Node *)malloc(sizeof(Node));
    if (p == NULL)
    {
        printf("Не удалось выделить память\n");
        return 1;
    }
    p->val = x;
    p->next = pstack->top;
    pstack->top = p;
    return 0;
}

int pop(Stack *pstack)
{
    if (!is_empty(pstack))
    {
        Node *node = pstack->top;
        int res = node->val;
        pstack->top = node->next;
        free(node);
        return res;
    }
    return INT_MIN;
}

void init_stack(Stack *pstack)
{
    pstack->top = NULL;
}

bool is_empty(Stack *pstack)
{
    return (pstack->top == NULL) ? true : false;
}

void print_stack(Stack *pstack)
{
    Stack temp;
    init_stack(&temp);
    if (pstack == NULL)
    {
        return;
    }
    while (!is_empty(pstack)){
        int x = pop(pstack);
        push(&temp, x);
        printf("%d ", x);
    }
    printf("\n");
    while (!is_empty(&temp)){
        push(pstack, pop(&temp));
    }
}


int stack_size(Stack *pstack)
{
    int count = 0;
    Stack temp;
    init_stack(&temp);
    while(!is_empty(pstack))
    {
        push(&temp, pop(pstack));
        count ++;
    }
    while (!is_empty(&temp))
    {
        push(pstack, pop(&temp));
    }
    return count;
}

void clear_stack(Stack *pstack)
{
    while(!is_empty(pstack))
    {
        pop(pstack);
    }
}

void edit_value(Stack *pstack, int number, int value)
{
    Stack temp_stack;
    init_stack(&temp_stack);
    for (; number > 1; number--)
    {
        push(&temp_stack, pop(pstack));
    }
    pop(pstack);
    push(pstack, value);
    while(!is_empty(&temp_stack))
    {
        push(pstack, pop(&temp_stack));
    }
}

