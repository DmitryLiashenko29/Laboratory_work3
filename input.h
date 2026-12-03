#ifndef INPUT
#define INPUT
#include "stack.h"
#include <stdio.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <string.h>
#define OK 0 
#define NUM_END 1
#define NUM_EOF 2
#define NUM_RANGE 3
#define NUM_FORMAT 4
#define OPEN_ERR 5
#define CLOSE_ERR 6
#define WRONG_NUM 7

int write_file(char *filename, Stack *pstack);
int print_file(char *filename);
int get_number(int *result);
#endif
