#ifndef UT_H
#define UT_H

#include "parser.h"
#include <stdlib.h>
#include <string.h>
#define ROJO   "\033[31m"
#define RESET  "\033[0m"

extern char tipoDeDato[100];
extern char * name;
extern Token token;
extern char out[10000];
extern char outError[10000];
extern int error;

int ut();

#endif
