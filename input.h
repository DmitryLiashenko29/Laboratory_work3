#ifndef INPUT
#define INPUT
#include "stack.h"
#include <stdio.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <string.h>
#include "sort.h"

#define OK 0 
#define NUM_END 1
#define NUM_EOF 2
#define NUM_RANGE 3
#define NUM_FORMAT 4
#define OPEN_ERR 5
#define CLOSE_ERR 6
#define WRONG_NUM 7

#define INSERTION_SORT 8
#define MERGE_SORT 9
#define MAX 70000
#define STEP1 1000
#define STEP2 2000
#define STEP3 5000
#define STEP_THRESHOLD 20000

int write_file(char *filename, Stack *pstack);
int print_file(char *filename);
int generate_file(char *filename, int size);
int load_file(char *filename, Stack *pstack);
double meashure_time(int func_number, Stack *source);
int get_number(int *result);
int get_step(int n);
#endif
