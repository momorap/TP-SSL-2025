#include "scanner.h"
#include "parser.h"
#include <stdio.h>
#include <stdlib.h>

char tipoDeDato[100];

int main(){
    while (GetNextToken(&token))
    {
        strcpy(tipoDeDato, TokenTypeAString(token.type));
        out[0] = '\0';
        dcl();
        if (token.type != TK_SEMI)
            perror("error de sintaxis\n");
        printf("%s: %s %s", name, out, tipoDeDato);
    }
}