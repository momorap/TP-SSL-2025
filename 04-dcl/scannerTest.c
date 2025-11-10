#include "scanner.h"
#include <stdio.h>



int main(int argc, char* argv[]){
    if (argc < 2)
    {
        printf("No se dio archivo de entrada."); 
        return -1; 
    }
    //lectura while de un archivo input y arrojar resultados de tokens leidos en output
    
    FILE* file = fopen(argv[1], "r");
    
    Token* tokens = tokenize(file); 

    fclose(file);
    destroy_tokens(tokens); 
    
    return 0;
}

