#ifndef SCANNER_H
#define SCANNER_H

#include <stdio.h>
#include <stdbool.h>

typedef enum 
{
    // Palabras clave
    TK_INT, TK_CHAR, TK_VOID, TK_FLOAT, TK_DOUBLE,
    TK_SHORT, TK_LONG, TK_SIGNED, TK_UNSIGNED,
    
    // Identificadores
    TK_IDENT,

    // Numeros
    TK_NUMBER,
    
    // Operadores
    TK_LPAREN, TK_RPAREN, TK_LBRACK, TK_RBRACK, TK_STAR, TK_PARENS,
    
    // Punctuators
    TK_SEMI,

    // Error    
    LexError,

    // Fin de archivo
    TK_EOF
} TokenType;

typedef int TokenValue; //int porque guardamos solo el tokenvalue de Ints leidos dentro de []
                        // tokenValue = -1 implica no valor
typedef struct{
    TokenType type;
    TokenValue value;
    const char* lexeme;
} Token;

bool GetNextToken(Token *t);
const char* TokenTypeAString(Token token);
//FILE* SetSource(FILE *);
//FILE* GetSource(FILE *);

#endif