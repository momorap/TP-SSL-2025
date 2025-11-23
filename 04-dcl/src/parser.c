#include "parser.h"
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "ut.h"

void dcl(){
    if(error == -1){
        return;
    }
    int ns;
    
    for (ns = 0; GetNextToken(&token) && token.type == TK_STAR; ns++);
    
    dirdcl();
    
    while (ns-- > 0)
        strcat(out, "puntero a ");
}


void dirdcl(){
    if(error == -1){
        return;
    }
    
    if(token.type == TK_LPAREN){  // (dcl)
    
        dcl();
            
        if(token.type != TK_RPAREN){
            strcat(outError, "error: falta )");
            error = -1;
        }
        
    } else if(token.type == TK_IDENT){ //nombre de variable
    
        name = strdup(token.lexeme);
    
    } else{
        strcat(outError,"error: nombre o (dcl) esperado");
        error = -1;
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
                    strcat(outError,"error: falta )");
                    error = -1;
                    break;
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
                    }
                    break;
                
                case TK_RBRACK:
                    strcat(out, "arreglo de ");
                    break;
                
                default:
                    strcat(outError,"error: falta ]"); //probar
                    error = -1;
                    break;
            }
        }
    }
}
