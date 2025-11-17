#include "scanner.h"
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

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
        char buf[64];
        char *p = buf;
        *p++ = c;
        while (isalnum(c = getchar()) || c == '_')
            *p++ = c;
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
        case '(': 
            if((c = getchar()) == ')'){
                t->type = TK_PARENS; t->lexeme = "()";
            } else {
                t->type = TK_LPAREN; t->lexeme = "(";
                ungetc(c, stdin);
            }
            break;
        case ')': t->type = TK_RPAREN; t->lexeme = ")"; break;
        case '[': t->type = TK_LBRACK; t->lexeme = "["; break;
        case ']': t->type = TK_RBRACK; t->lexeme = "]"; break;
        case '*': t->type = TK_STAR; t->lexeme = "*"; break;
        case ';': t->type = TK_SEMI; t->lexeme = ";"; break;
        default: t->type = LexError; return false;
    }

    return true;
}

const char* TokenTypeAString(TokenType type) {
    switch (type) {
        // Palabras clave
        case TK_INT:       return "TK_INT";
        case TK_CHAR:      return "TK_CHAR";
        case TK_VOID:      return "TK_VOID";
        case TK_FLOAT:     return "TK_FLOAT";
        case TK_DOUBLE:    return "TK_DOUBLE";
        case TK_SHORT:     return "TK_SHORT";
        case TK_LONG:      return "TK_LONG";
        case TK_SIGNED:    return "TK_SIGNED";
        case TK_UNSIGNED:  return "TK_UNSIGNED";

        // Identificadores
        case TK_IDENT:     return "TK_IDENT";

        // Numeros
        case TK_NUMBER:    return "TK_NUMBER";

        // Operadores
        case TK_LPAREN:    return "TK_LPAREN";
        case TK_RPAREN:    return "TK_RPAREN";
        case TK_LBRACK:    return "TK_LBRACK";
        case TK_RBRACK:    return "TK_RBRACK";
        case TK_STAR:      return "TK_STAR";

        // Punctuators
        case TK_SEMI:      return "TK_SEMI";

        // Error
        case LexError:     return "LexError";

        // Fin de archivo
        case TK_EOF:       return "TK_EOF";

        // Default
        default:           return "UnknownToken";
    }
}
