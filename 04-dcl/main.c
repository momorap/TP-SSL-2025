#include "parser.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char tipoDeDato[100];
char * name;
Token token;
char out[10000];

int main(){
    while (GetNextToken(&token))
    {
        strcpy(tipoDeDato, TokenTypeAString(token));
        out[0] = '\0';
        dcl();
        // if (token.type != TK_SEMI)
            // perror("error de sintaxis\n");
        printf("%s: %s%s\n", name, out, tipoDeDato);
    }
}