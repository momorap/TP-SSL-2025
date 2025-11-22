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

static inline bool isNonDigit(const char character)
{
    return isalpha(character) || character == '_'; 
}

static bool isKeyword(const char* const buffer, TokenType* const type) // efecto de lado: Asigna el token type
{
    for (int i = 0; keywords[i].word != NULL; i++)
    {
        if(strcmp(buffer, keywords[i].word) == 0)
        {
            *type = keywords[i].type;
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
        if(len < MAX - 2)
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
    int character;
    while ((character = getchar()) == ' ' || character == '\t' || character == '\n');

    if (character == EOF) {
        token->value = 0;
        token->type = TK_EOF;
        return false;
    }
    
    /* Palabras clave */
    if (isNonDigit(character)) {
        char buf[MAX];
    
        readWhile(isNonDigitOrIsDigit, buf, character); 

        if(!isKeyword(buf, &(token->type)))
            token->type = TK_IDENT;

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
   // printf("Se leyo: %s\n", t->lexeme);
    return true;
}

const char* TokenTypeAString(Token token) {
    
    switch (token.type) {
        // Palabras clave
        case TK_INT:       return "INT";
        case TK_CHAR:      return "CHAR";
        case TK_VOID:      return "VOID";
        case TK_FLOAT:     return "FLOAT";
        case TK_DOUBLE:    return "DOUBLE";
        case TK_SHORT:     return "SHORT";
        case TK_LONG:      return "LONG";
        case TK_SIGNED:    return "SIGNED";
        case TK_UNSIGNED:  return "UNSIGNED";

        // Identificadores
        case TK_IDENT:      return token.lexeme;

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
