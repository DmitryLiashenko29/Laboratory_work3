#ifndef INPUT
#define INPUT
#include "stack.h"
#include <stdio.h>
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#define NUM_OK      0   /* число прочитано */
#define NUM_EOL     1   /* конец строки (Enter) */
#define NUM_EOF     2   /* конец ввода (Ctrl+D) */
#define NUM_RANGE   3   /* число вне диапазона */
#define NUM_FORMAT  4   /* недопустимый символ */


int parse_sequence(char *seq, Stack *pstack);
void write_file(FILE *fp, Stack *pstack);
void print_file(FILE *fp);
int get_number(int *result);
#endif
