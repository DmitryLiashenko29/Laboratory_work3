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
    if (pstack->top != NULL)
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

char *print_stack(Stack *pstack, char *str_stack, size_t s)
{
    Stack temp;
    temp.top = NULL;
    if (pstack == NULL || s == 0)
    {
        return NULL;
    }
    bool fl = true;
    str_stack[0] = '\0';
    size_t used = 0;
    while (pstack->top != NULL)
    {
        int x = pop(pstack);
        push(&temp, x);
        size_t r = s - used;
        int n = snprintf(str_stack + used, r, "%d ", x);
        if (n < 0  || (size_t)n >= r)
        {
            fl = false;
            break;
        }
        used += (size_t)n;
    }

    while (temp.top != NULL)
    {
        push(pstack, pop(&temp));
    }
    return fl ? str_stack : NULL;
}

void clear_stack(Stack *pstack)
{
    while (pstack->top != NULL)
    {
        pop(pstack);
    }
}

void edit_value(Stack *pstack, int number, int value)
{
    Stack temp_stack;
    temp_stack.top = NULL;
    for (; number > 1; number--)
    {
        push(&temp_stack, pop(pstack));
    }
    pop(pstack);
    push(pstack, value);
    while (temp_stack.top != NULL)
    {
        push(pstack, pop(&temp_stack));
    }
}

