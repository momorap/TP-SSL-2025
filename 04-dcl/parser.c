#include "parser.h"
#include "scanner.h"
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

Token *tokenActual;


void dcl(){
    int ns;
    for (ns = 0; GetNextToken(&tokenActual) && tokenActual->type == TK_STAR; ns++);
    dirdcl();
    while (ns-- > 0)
        strcat(out, "puntero a ");
}

void dirdcl(){
    Token* siguienteToken;

    if(tokenActual->type == TK_LPAREN){  // (dcl)
        dcl();
        if(tokenActual->type != TK_RPAREN){
            printf("error falta )\n");
        }
    } else if(tokenActual->type == TK_IDENT){ //nombre de variable
        name = strdup(tokenActual->lexeme);
    } else{
        printf("error: nombre o (dcl) esperado\n");
    }
    while(GetNextToken(&siguienteToken) && (siguienteToken->type == TK_PARENS || siguienteToken->type == TK_CORCH)){ // verifica si es una funcion o un array
        
    }

    
}