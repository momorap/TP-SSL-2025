#include "scanner.h"


static Token* get_next_token(FILE* stream)
{
    Token* token = malloc(sizeof(Token));
    memset(token, 0, sizeof(Token)); 
    
    
}


Token* tokenize(FILE* file)
{
    Token* token; 

}

void destroy_tokens(Token* token)
{
    if (token == NULL) // Caso Base 
        return; 

    destroy_tokens(token->next); // Caso Recursivo
    free(token); 
    return;   
}