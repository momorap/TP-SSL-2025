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

bool GetNextToken(Token *t) {
    int c;
    while ((c = getchar()) == ' ' || c == '\t' || c == '\n');

    if (c == EOF) {
        t->value = 0;
        t->type = TK_EOF;
        return false;
    }
    
    /* Palabras clave */
    if (isalpha(c) || c == '_') {
        int len = 0;
        char buf[MAX];
        char *p = buf;
        *p++ = c;
        len++;
        while (isalnum(c = getchar()) || c == '_'){
            if(len > MAX - 2){
                t->type = LexError;
                return false;
            }
            else{
                *p++ = c;
            }
        }    
        *p = '\0';
        ungetc(c, stdin);

        for (int j = 0; keywords[j].word != NULL; j++) {
            if (strcmp(buf, keywords[j].word) == 0) {
                t->type = keywords[j].type;
                t->lexeme = strdup(buf);
                return true;
            }
        }

        t->type = TK_IDENT;
        t->lexeme = strdup(buf);
        return true;
    }

    /* Números */
    if (isdigit(c)) {
        char buf[64];
        char *p = buf;
        *p++ = c;
        while (isdigit(c = getchar()))
            *p++ = c;
        *p = '\0';
        ungetc(c, stdin);
        t->type = TK_NUMBER;
        t->value = atoi(buf);
        t->lexeme = strdup(buf);
        return true;
    }

    /* Operadores y Puntuators */
    switch (c) {
        case '(': t->type = TK_LPAREN; t->lexeme = "("; break;
        case ')': t->type = TK_RPAREN; t->lexeme = ")"; break;
        case '[': t->type = TK_LBRACK; t->lexeme = "["; break;
        case ']': t->type = TK_RBRACK; t->lexeme = "]"; break;
        case '*': t->type = TK_STAR; t->lexeme = "*"; break;
        case ';': t->type = TK_SEMI; t->lexeme = ";"; break;
        default: t->type = LexError; return false;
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
