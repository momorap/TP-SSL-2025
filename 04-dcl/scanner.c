#include "scanner.h"
#include <string.h>
#include <ctype.h>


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
        case '(': t->type = TK_LPAREN; t->lexeme = "("; break;
        case ')': t->type = TK_RPAREN; t->lexeme = ")"; break;
        case '[': t->type = TK_LBRACK; t->lexeme = "["; break;
        case ']': t->type = TK_RBRACK; t->lexeme = "]"; break;
        case '*': t->type = TK_STAR; t->lexeme = "*"; break;
        case ';': t->type = TK_SEMI; t->lexeme = ";"; break;
        default: t->type = LexError; return false;
    }

    return true;
}
