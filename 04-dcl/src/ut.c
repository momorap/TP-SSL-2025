#include <stdio.h>
#include "ut.h"

char tipoDeDato[100];
char * name;
Token token;
char out[10000];
char outError[10000];
int error = 0;

int ut(){
    while (GetNextToken(&token))
    {
        strcpy(tipoDeDato, TokenTypeAString(token));
        out[0] = '\0';
        dcl();
        if (error == -1){
            printf(ROJO"%s en la declaracion de: %s \n"RESET,outError, name);
            return -1;
        }
        if (token.type != TK_SEMI){
            printf(ROJO"error: error de sintaxis en la declaracion de: %s \n"RESET, name);
            return -1;
        }
    
        printf("%s: %s%s\n", name, out, tipoDeDato);
    }
}
