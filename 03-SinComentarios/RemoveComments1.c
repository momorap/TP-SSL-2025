#include <stdio.h>

int main() {
    int c = 0;
    
    fuera:
        switch (c = getchar()){
            case EOF:
                goto fin;
            case '\'':
                putchar(c);
                goto caracter;
            case '\"':
                putchar(c);
                goto cadena;
            case '/':
                goto casiComentario;
            case '*':
                putchar(c);
                goto fuera;
            case '\\':
                putchar(c);
                goto fuera;
            case '\n':
                putchar(c);
                goto fuera;
            default:
                putchar(c);
                goto fuera;
        }

    caracter:
        switch (c = getchar()){
            case EOF:
                goto fin;
            case '\'':
                putchar(c);
                goto fuera;
            case '\"':
                putchar(c);
                goto caracter;
            case '/':
                putchar(c);
                goto caracter;
            case '*':
                putchar(c);
                goto caracter;
            case '\\':
                putchar(c);
                goto escapeChar;
            case '\n':
                putchar(c);
                goto caracter;
            default:
                putchar(c);
                goto caracter;
        }

    escapeChar:
        switch (c = getchar()){
            case EOF:
                goto fin;
            case '\'':
                putchar(c);
                goto caracter;
            case '\"':
                putchar(c);
                goto caracter;
            case '/':
                putchar(c);
                goto caracter;
            case '*':
                putchar(c);
                goto caracter;
            case '\\':
                putchar(c);
                goto caracter;
            case '\n':
                putchar(c);
                goto caracter;
            default:
                putchar(c);
                goto caracter;
        }

    cadena:
        switch (c = getchar()){
            case EOF:
                goto fin;
            case '\'':
                putchar(c);
                goto cadena;
            case '\"':
                putchar(c);
                goto fuera;
            case '/':
                putchar(c);
                goto cadena;
            case '*':
                putchar(c);
                goto cadena;
            case '\\':
                putchar(c);
                goto escapeCadena;
            case '\n':
                putchar(c);
                goto cadena;
            default:
                putchar(c);
                goto cadena;
        }
    
    escapeCadena:
        switch (c = getchar()){
            case EOF:
                goto fin;
            case '\'':
                putchar(c);
                goto cadena;
            case '\"':
                putchar(c);
                goto cadena;
            case '/':
                putchar(c);
                goto cadena;
            case '*':
                putchar(c);
                goto cadena;
            case '\\':
                putchar(c);
                goto cadena;
            case '\n':
                putchar(c);
                goto cadena;
            default:
                putchar(c);
                goto cadena;
        }

    casiComentario:
        switch (c = getchar()){
            case EOF:
                goto fin;
            case '\'':
                putchar('/');
                putchar(c);
                goto caracter;
            case '\"':
                putchar('/');
                putchar(c);
                goto cadena;
            case '/':
                goto unaLinea;
            case '*':
                goto multiLinea;
            case '\\':
                putchar('/');
                putchar(c);
                goto fuera;
            case '\n':
                putchar('/');
                putchar(c);
                goto fuera;
            default:
                putchar('/');
                putchar(c);
                goto fuera;
        }
    

    unaLinea:
        switch (c = getchar()){
            case EOF:
                goto fin;
            case '\'':
                goto unaLinea;
            case '\"':
                goto unaLinea;
            case '/':
                goto unaLinea;
            case '*':
                goto unaLinea;
            case '\\':
                goto unaLinea;
            case '\n':
                putchar(c);
                goto fuera;
            default:
                goto unaLinea;
        }
     
    multiLinea:
        switch (c = getchar()){
            case EOF:
                goto fin;
            case '\'':
                goto multiLinea;
            case '\"':
                goto multiLinea;
            case '/':
                goto multiLinea;
            case '*':
                goto casiFinMulti;
            case '\\':
                goto multiLinea;
            case '\n':
                goto multiLinea;
            default:
                goto multiLinea;
        }

    casiFinMulti:
        switch(c = getchar()){
            case EOF:
                goto fin;
            case '\'':
                goto multiLinea;
            case '\"':
                goto multiLinea;
            case '/':
                putchar(' ');
                goto fuera;
            case '*':
                goto multiLinea;
            case '\\':
                goto multiLinea;
            case '\n':
                goto multiLinea;
            default:
                goto multiLinea;
        }
    fin:
    return 0;
}