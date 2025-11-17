#include "parser.h"
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

extern char * name;
extern Token token;
extern char out[10000];

void dcl(){
    int ns;
    for (ns = 0; token.type == TK_STAR && GetNextToken(&token); ns++);
    dirdcl(); 
    while (ns-- > 0)
        strcat(out, "puntero a ");
}

void dirdcl(){
    Token siguienteToken;

    if(token.type == TK_LPAREN){  // (dcl)
        dcl();

        GetNextToken(&token);
        if(token.type != TK_RPAREN)
        {
            perror("error: falta )\n");
            printf("Token Leído: %d y lexema leído: %s \n", token.type, token.lexeme);
            
        }
    } else if(token.type == TK_IDENT){ //nombre de variable
        name = strdup(token.lexeme);
    } else{
        perror("error: nombre o (dcl) esperado\n");
    }
    GetNextToken(&token);

    while(token.type == TK_LBRACK || token.type == TK_LPAREN){ // verifica si es una funcion o un array
        
        //if(siguienteToken.type == TK_PARENS){ 
        //   strcat(out, "función que regresa ");
        //} else {
        
        if(token.type == TK_LPAREN)
        {
            GetNextToken(&token);
            if (token.type != TK_RPAREN)
                perror("error: falta ) en función");
            strcat(out, "función que regresa ");
        }
        else {   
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
        GetNextToken(&token); 
    }   
}
