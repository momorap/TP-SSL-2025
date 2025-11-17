#include "parser.h"
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

extern char * name;
extern Token token;
extern char out[10000];

void dcl(){
    int ns;
    for (ns = 0; GetNextToken(&token) && token.type == TK_STAR; ns++);
    dirdcl(); 
    while (ns-- > 0)
        strcat(out, "puntero a ");
}

void dirdcl(){
    Token siguienteToken;

    if(token.type == TK_LPAREN){  // (dcl)
        dcl();

        if(token.type != TK_RPAREN){
            perror("error: falta )\n");
        }
        
    } else if(token.type == TK_IDENT){ //nombre de variable
        name = strdup(token.lexeme);
    } else{
        perror("error: nombre o (dcl) esperado\n");
    }
    
    while(GetNextToken(&siguienteToken) && (siguienteToken.type == TK_PARENS || siguienteToken.type == TK_LBRACK)){ // verifica si es una funcion o un array
        
        if(siguienteToken.type == TK_PARENS){
            strcat(out, "función que regresa ");
        } else{
            
            GetNextToken(&siguienteToken);
            int tipoLeido = siguienteToken.type;
            
            switch(tipoLeido){
                
                case TK_NUMBER:
                    const char *n_array = siguienteToken.lexeme;
                    
                    if(GetNextToken(&siguienteToken) && siguienteToken.type == TK_RBRACK){
                        strcat(out, "arreglo de ");
                        strcat(out, n_array);
                        strcat(out, " ");
                    }
                    break;
                
                case TK_RBRACK:
                    strcat(out, "arreglo de ");
                    break;
                
                default:
                    perror("error: falta ]");
                    break;
            }
        }    
    }    
}
