#pragma once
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
void edit_value(Stack *pstack, int number, int value);
void clear_stack(Stack *pstack);
char *print_stack(Stack *pstack, char *str, size_t size);
