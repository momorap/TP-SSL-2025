#include <stdio.h>
#include "ut.h"

char tipoDeDato[100];
char * name;
char out[10000];
char outError[10000];
int error = 0;
Token token;

int ut(){
    while (GetNextToken(&token))
    {
        strcpy(tipoDeDato, TokenTypeAString(token));
        out[0] = '\0';
        dcl();
        if (error == -1){
            fprintf(stderr, ROJO"%s en la declaracion de: %s \n"RESET,outError, name);
            return -1;
        }
        if (token.type != TK_SEMI){
            fprintf(stderr, ROJO"error: error de sintaxis en la declaracion de: %s \n"RESET, name);
            return -1;
        }
    
        printf("%s: %s%s\n", name, out, tipoDeDato);
    }
}
