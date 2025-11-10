#include "scanner.h"
#include <stdio.h>
#include <stdlib.h>

int main(){
    Token token;
    while (GetNextToken(&token))
    {
        printf("Lexema: %s\nTipo de token: %s\n", token.lexeme, TokenTypeAString(token.type));
    }   
}