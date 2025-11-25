#include "scanner.h"
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <stdio.h>

#define MAX 64


typedef struct { const char *word; TokenType type; } Keyword;

static Keyword keywords[] = {
    {"int", TK_INT}, {"char", TK_CHAR}, {"void", TK_VOID},
    {"float", TK_FLOAT}, {"double", TK_DOUBLE},
    {"short", TK_SHORT}, {"long", TK_LONG},
    {"signed", TK_SIGNED}, {"unsigned", TK_UNSIGNED},
    {NULL, 0}
};


nodoIdent* listaIdent = NULL;


static inline bool isNonDigit(const char character)
{
    return isalpha(character) || character == '_'; 
}

static bool isKeyword(const char* const buffer, Token* const token) // efecto de lado: Asigna el token type
{
    for (int i = 0; keywords[i].word != NULL; i++)
    {
        if(strcmp(buffer, keywords[i].word) == 0)
        {
            token->type = keywords[i].type;
            token->value = -1;
            return true;
        }
    }
    return false;
}

static void readWhile(int (*condition)(int), char* buffer_ptr, int character)
{
    int len = 0;

    do 
    {
        if(len < MAX - 1)
            *buffer_ptr++ = character;
        ++len;
    } while(condition(character = getchar()));
    
    *buffer_ptr = '\0';

    ungetc(character, stdin); 
}

static inline int isNonDigitOrIsDigit(const int character)
{
    return isNonDigit(character) || isdigit(character);
}

bool GetNextToken(Token* const token) {
    token->value = -1; //default: token no tiene valor
    int character;
    while ((character = getchar()) == ' ' || character == '\t' || character == '\n');

    if (character == EOF) {
        token->type = TK_EOF;
        return false;
    }
    
    /* Palabras clave */
    if (isNonDigit(character)) {
        char buf[MAX];
    
        readWhile(isNonDigitOrIsDigit, buf, character); 

        if(!isKeyword(buf, token)){
            token->type = TK_IDENT;
            token->value = obtenerIndex(buf);
        }
        token->lexeme = strdup(buf);
        return true;
    }

    /* Números */
    if (isdigit(character)) {
        char buf[MAX];

        readWhile(isdigit, buf, character);

        token->type = TK_NUMBER;
        token->value = atoi(buf);
        token->lexeme = strdup(buf);

        return true;
    }

    /* Operadores y Puntuators */

    switch (character) {
        case '(': token->type = TK_LPAREN; token->lexeme = "("; break;
        case ')': token->type = TK_RPAREN; token->lexeme = ")"; break;
        case '[': token->type = TK_LBRACK; token->lexeme = "["; break;
        case ']': token->type = TK_RBRACK; token->lexeme = "]"; break;
        case '*': token->type = TK_STAR; token->lexeme = "*"; break;
        case ';': token->type = TK_SEMI; token->lexeme = ";"; break;
        default: token->type = LexError; return false;
    }

    return true;
}

const char* TokenTypeAString(Token token) {
    
    switch (token.type) {
        // Palabras clave
        case TK_INT:       return "int";
        case TK_CHAR:      return "char";
        case TK_VOID:      return "void";
        case TK_FLOAT:     return "float";
        case TK_DOUBLE:    return "double";
        case TK_SHORT:     return "short";
        case TK_LONG:      return "long";
        case TK_SIGNED:    return "signed";
        case TK_UNSIGNED:  return "unsigned";

        // Identificadores
        case TK_IDENT:      return obtenerIdentDeTabla(token.value);

        // Numeros
        case TK_NUMBER:    return "NUMBER";

        // Operadores
        case TK_LPAREN:    return "LPAREN";
        case TK_RPAREN:    return "RPAREN";
        case TK_LBRACK:    return "LBRACK";
        case TK_RBRACK:    return "RBRACK";
        case TK_STAR:      return "STAR";

        // Punctuators
        case TK_SEMI:      return "SEMI";

        // Error
        case LexError:     return "LexError";

        // Fin de archivo
        case TK_EOF:       return "EOF";

        // Default
        default:           return "UnknownToken";
    }
}

int obtenerIndex(char* buf){

    nodoIdent* actual = listaIdent;
    nodoIdent* anterior =  NULL;
    int indexBusqueda = 0;

    while(actual != NULL){
        if(strcmp(actual->identificador, buf) == 0){
            return indexBusqueda;
        }
        anterior = actual;
        actual = actual->nextNodo;
        indexBusqueda++;
    }

    nodoIdent* nuevoNodo = nuevoNodoIdent(buf);

    if(anterior == NULL){ //primer elemento de lista, mantiene tablaIndex = 0
        listaIdent = nuevoNodo;
    } else{
        anterior->nextNodo = nuevoNodo;
    }

    return indexBusqueda;
}

nodoIdent* nuevoNodoIdent(char* buf) {
    nodoIdent* nuevoNodo = malloc(sizeof(nodoIdent));
    
    if (!nuevoNodo) { // verifica si malloc NO exitoso
        perror("malloc");
        exit(1);
    }
    
    nuevoNodo->identificador = strdup(buf);
    nuevoNodo->nextNodo = NULL;
    return nuevoNodo;
}

char* obtenerIdentDeTabla(int index){
    nodoIdent* actual = listaIdent;
    int i;

    for (i = 0; i < index && actual != NULL; i++){
        actual = actual->nextNodo;
    }
    if(actual == NULL){
        return "Error, valor de identificador invalido.";
    } else{
        return actual->identificador;
    }


}