#ifndef INPUT
#define INPUT
#include "stack.h"
#define BUFF_SIZE 1000
int parse_sequence(char *seq, Stack *pstack);
void print_file(FILE *fp, Stack *pstack);
#endif
