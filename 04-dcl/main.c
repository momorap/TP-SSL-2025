#include "parser.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define ROJO   "\033[31m"
#define RESET  "\033[0m"

char tipoDeDato[100];
char * name;
Token token;
char out[10000];
char outError[10000];
int error = 0;

int main(){
    while (GetNextToken(&token))
    {
        strcpy(tipoDeDato, TokenTypeAString(token));
        if(strcmp(tipoDeDato , "LexError") == 0){
            printf(ROJO"error: identificador esperado  \n"RESET);
            return -1;
        }
        out[0] = '\0';
        dcl();
        if (error == -1){
            printf(ROJO"%s en la declaracion de: %s \n"RESET,outError, name);
            return -1;
        }
        if (error == -2){
             printf(ROJO"%s \n"RESET,outError);
             return -2;
        }
        if (token.type != TK_SEMI){
            printf(ROJO"error: error de sintaxis en la declaracion de: %s \n"RESET, name);
            return -1;
        }
    
        printf("%s: %s%s\n", name, out, tipoDeDato);
    }
}