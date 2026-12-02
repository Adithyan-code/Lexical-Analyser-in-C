#ifndef LEXICAL_H
#define LEXICAL_H

#include <stdio.h>

#define FAILURE -1
#define SUCCESS 0

int command_validation(int argc, char *argv[]);
int lexical_analysis(FILE *input_fptr);

#endif
