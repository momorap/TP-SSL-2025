#ifndef SCANNER_H
#define SCANNER_H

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
    TK_LPAREN, TK_RPAREN, TK_LBRACK, TK_RBRACK, TK_STAR,
    
    // Punctuators
    TK_SEMI,

    // Error    
    LexError,

    // Fin de archivo
    TK_EOF
} TokenType;

typedef int TokenValue; //int porque guardamos solo el tokenvalue de Ints leidos dentro de []
                        //o el index dentro de la tabla de identificadores
                        // tokenValue = -1 implica no valor
typedef struct{
    TokenType type;
    TokenValue value;
    const char* lexeme;
} Token;

typedef struct nodoIdent{
    char* identificador;
    struct nodoIdent* nextNodo;
} nodoIdent;

bool GetNextToken(Token *t);
const char* TokenTypeAString(Token token);
int obtenerIndex(char* buf);
nodoIdent* nuevoNodoIdent(char* buf);
char* obtenerIdentDeTabla(int index);

//FILE* SetSource(FILE *);
//FILE* GetSource(FILE *);

#endif