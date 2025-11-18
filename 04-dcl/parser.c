#include "parser.h"
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "scanner.h"

extern char * name;
extern Token token;
extern char out[10000];

void dcl(){
    int ns;
    printf("Soy un dcl  y voy a ver si encuentro puntero \n");
    for (ns = 0; GetNextToken(&token) && token.type == TK_STAR; ns++);
    printf("Soy un dcl y voy a dirdcl \n");
    dirdcl(); 
    printf("Soy un dcl y sali de un dirdcl \n");
    while (ns-- > 0)
        strcat(out, "puntero a ");
}

void dirdcl(){
    Token siguienteToken;

    if(token.type == TK_LPAREN){  // (dcl)
        printf("Pase por entrada post LPAREN \n");
        dcl();
        printf("Pase por salida post LPAREN \n");
        
        if(token.type != TK_RPAREN){
            printf("error: falta ), Se Leyo: ");
            printf("%s\n", token.lexeme);
        }
        GetNextToken(&token);
        
    } else if(token.type == TK_IDENT){ //nombre de variable
        printf("Pase por else if TK IDENT \n");
        name = strdup(token.lexeme);
        GetNextToken(&token);
    } else{
        printf("error: nombre o (dcl) esperado, llego: ");
        printf("%s\n", token.lexeme);
    }
    //printf("Pase por else if lectura pre while \n");


    while(token.type == TK_PARENS || token.type == TK_LBRACK){ // verifica si es una funcion o un array
        printf("Pase por else if ADENTRO DE WHILE\n");
        if(token.type == TK_PARENS){
            strcat(out, "funcion que regresa ");
        } else{
            
            GetNextToken(&token);
            int tipoLeido = token.type;
            
            switch(tipoLeido){
                
                case TK_NUMBER:
                    const char *n_array = token.lexeme;
                    
                    if(GetNextToken(&token) && token.type == TK_RBRACK){
                        strcat(out, "arreglo de ");
                        strcat(out, n_array);
                        strcat(out, " de ");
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
