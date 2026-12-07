#ifndef STACK
#define STACK
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <limits.h>

typedef struct Node{
    int val;
    struct Node * next;
} Node;

typedef struct{
    Node * top;
} Stack;

int pop(Stack *pstack);
int push(Stack *pstack, int x);
void init_stack(Stack *pstack);
bool is_empty(Stack *pstack);
void edit_value(Stack *pstack, int number, int value);
void clear_stack(Stack *pstack);
void print_stack(Stack *pstack);

#endif 