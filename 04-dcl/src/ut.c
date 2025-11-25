#include <stdio.h>
#include "ut.h"



extern char * name;
extern char out[10000];
extern Token token; 



int ut(){
    char tipoDeDato[100];
    
    while (GetNextToken(&token))
    {
        strcpy(tipoDeDato, TokenTypeAString(token));
        if (identificador(token) == (-1) ){
             fprintf(stderr, ROJO"error: se esperaba un idenfiticador valido  \n"RESET );
            return -1;
        }
        memset(out, 0, 10000);

        int errn = dcl();

        if (errn == -1)
            return -1;

        if (token.type != TK_SEMI){
            fprintf(stderr, ROJO"error: error de sintaxis en la declaracion de: %s \n"RESET, name);
            return -1;
        }
    
        printf("%s: %s%s\n", name, out, tipoDeDato);
    }
    if (token.type !=  TK_EOF){
        fprintf(stderr, ROJO" error: se esperaba un idenfiticador valido  \n"RESET );
    }
    return 0;
}
