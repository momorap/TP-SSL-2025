#ifndef _H_SCANNER
#define _H_SCANNER

#include <stdio.h>

typedef enum 
{
    IDENTIFICADOR,
    LITERAL,
    OPERATOR,
    PUNCTUATOR,
    ERROR,
} TokenType;

typedef struct{
    TokenType type; 
    char lexema[100];
    Token* next; 
} Token;


Token* tokenize(FILE* file);
void destroy_tokens(Token* tokens);
#endif
