#ifndef SCANNER_H
#define SCANNER_H

#include <stdio.h>
#include <stdbool.h>

typedef enum 
{
    TK_INT, TK_CHAR, TK_VOID, TK_FLOAT, TK_DOUBLE, TK_SHORT, TK_LONG, TK_SIGNED, TK_UNSIGNED, //palabras clave
    TK_IDENT,
    TK_NUMBER,
    TK_LPAREN, TK_RPAREN, TK_LBRACK, TK_RBRACK, TK_STAR, //operadores
    TK_SEMI, // punctuators
    LexError,
    TK_EOF
} TokenType;

typedef struct{
    TokenType type;
    TokenValue value;
    const char* lexeme;
} Token;

typedef int TokenValue; //int porque guardamos solo el tokenvalue de Ints leidos dentro de []

bool GetNextToken(Token *t);
FILE* SetSource(FILE *);
FILE* GetSource(FILE *);


typedef struct { const char *word; TokenType type; } Keyword;

#endif