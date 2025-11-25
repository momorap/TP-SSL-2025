#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#include "ut.h"
#include "parser.h"

char * name;
char out[10000];
Token token; 

#define ROJO   "\033[31m"
#define RESET  "\033[0m"


static void throwParseError(char* error_msg)
{
    fprintf(stderr, ROJO"%s en la declaracion de: %s \n"RESET,error_msg, name);
}

int dcl(){
    int ns;

    for (ns = 0; GetNextToken(&token) && token.type == TK_STAR; ns++);
    
    int errn = dirdcl();
    if(errn==-1)
        return -1;


    while (ns-- > 0)
        strcat(out, "puntero a ");


    return 0;
}


int dirdcl(){
    if(token.type == TK_LPAREN){  // (dcl)
    
        dcl();
            
        if(token.type != TK_RPAREN){
            throwParseError("error: falta )");
            return -1;
        }
        
    } else if(token.type == TK_IDENT){ //nombre de variable
    
        name = strdup(token.lexeme);
    
    } else{
        throwParseError("error: nombre o (dcl) esperado");
        return -1;
    }

    while(GetNextToken(&token) && (token.type == TK_LPAREN || token.type == TK_LBRACK)){ // verifica si es una funcion o un array

        if(token.type == TK_LPAREN){
            if(GetNextToken(&token)){
                int tipoLeido = token.type;
                switch (tipoLeido)
                {
                case TK_RPAREN:
                    strcat(out, "funcion que regresa ");
                    break;
                
                default:
                    throwParseError("error: falta )");
                    return -1;
                    
                }
            }
        } else if(GetNextToken(&token)){
            int tipoLeido = token.type;
            switch(tipoLeido){
                const char *n_array;
                case TK_NUMBER:
                    n_array = token.lexeme;
                    if(GetNextToken(&token) && token.type == TK_RBRACK){
                        strcat(out, "arreglo de ");
                        strcat(out, n_array);
                        strcat(out, " ");
                    } else{
                        throwParseError("error: falta ]");
                        return -1;
                    }
                    break;
                
                case TK_RBRACK:
                    strcat(out, "arreglo de ");
                    break;
                
                default:
                    throwParseError("error: falta ]");
                    return -1;
            }
        }
    }
    return 0;
}

int identificador(Token t) {
    switch(t.type) {
        case TK_INT:
        case TK_CHAR:
        case TK_VOID:
        case TK_FLOAT:
        case TK_DOUBLE:
        case TK_SHORT:
        case TK_LONG:
        case TK_SIGNED:
        case TK_UNSIGNED:
        case TK_IDENT:
            return 0;
        default:
            return -1;
    }
}
