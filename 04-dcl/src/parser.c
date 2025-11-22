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
    // printf("Soy un dcl  y voy a ver si encuentro puntero \n");
    for (ns = 0; GetNextToken(&token) && token.type == TK_STAR; ns++);
    // printf("Soy un dcl y voy a dirdcl \n");
    dirdcl(); 
    
    // printf("Soy un dcl y sali de un dirdcl \n");
    while (ns-- > 0)
        strcat(out, "puntero a ");
}


void dirdcl(){
    // Token siguienteToken;
    if(error == -1){
        return;
    }
    if(token.type == TK_LPAREN){  // (dcl)
      //  printf("Pase por entrada post LPAREN \n");
        dcl();
      //  printf("Pase por salida post LPAREN \n");
        
        if(token.type != TK_RPAREN){
            strcat(outError, "error: falta )");
            error = -1;
        }
        
    } else if(token.type == TK_IDENT){ //nombre de variable
       // printf("Pase por else if TK IDENT \n");
        name = strdup(token.lexeme);
        // GetNextToken(&token)
    } else{
        strcat(outError,"error: nombre de menos de 63 caracteres o (dcl) esperado");
        error = -1;
       
    }
    //printf("Pase por else if lectura pre while \n");

    while(GetNextToken(&token) && (token.type == TK_LPAREN || token.type == TK_LBRACK)){ // verifica si es una funcion o un array
        //printf("Pase por else if ADENTRO DE WHILE\n");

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
