#include "stack.h"
void push(Stack *pstack, Data x)
{
    Node *p = (Node *)malloc(sizeof(Node));
    if (p == NULL)
    {
        exit(1);
    }
    p->val = x;
    p->next = pstack->top;
    pstack->top = p; 
}

Data pop(Stack *pstack)
{
    if (!is_empty(pstack))
    {
        Node *node = pstack->top;
        Data res = node->val;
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

int is_empty(Stack *pstack)
{
    return (pstack->top == NULL) ? 1 : 0;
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
        Data x = pop(pstack);
        push(&temp, x);
        printf("%d ", x);
    }
    printf("\n");
    while (!is_empty(&temp)){
        push(pstack, pop(&temp));
    }
}

Data get_top(Stack *pstack)
{
    if (!is_empty(pstack))
    {
        Data num = pop(pstack);
        push(pstack, num);
        return num;
    }
    return INT_MIN;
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

void edit_value(Stack *pstack, int number, Data value)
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

void copy_stack(Stack *stack1, Stack *stack2){
    Stack temp;
    init_stack(&temp);

    while (!is_empty(stack1)){
        push(&temp, pop(stack1));
    }
    while (!is_empty(&temp)){
        Data x = pop(&temp);
        push(stack1, x);
        push (stack2, x);
    }
}
