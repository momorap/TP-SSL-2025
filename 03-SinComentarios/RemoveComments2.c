#include <stdio.h>

typedef enum {
    fuera,
    cadena,
    caracter,
    escapeCadena,
    escapeChar,
    casiComentario,
    unaLinea,
    multiLinea,
    casiFinMulti,
    N_ESTADOS           // Cantidad de estados
} Estado;

typedef enum {
    escribirCaracter,  // Escribir Caracter
    escribirEspacio,   // Escribir Espacio
    escribirConBarra,  // Escribir con Buffer
    hacerNada,         // No hacer nada
    N_ACCIONES         // Cantidad de acciones
} Accion;

typedef enum {
    COMILLA_SIMPLE,
    COMILLA_DOBLE,
    BARRA,
    ASTERISCO,
    BARRA_INVERTIDA,
    NUEVA_LINEA,
    OTRO,               // Otros caracteres
    N_CLASES            // Cantidad de clases de caracteres
} ClaseChar;

ClaseChar clasificar_char(int c) {
    switch (c) {
        case '\'': return COMILLA_SIMPLE;
        case '\"': return COMILLA_DOBLE;
        case '/':  return BARRA;
        case '*':  return ASTERISCO;
        case '\\': return BARRA_INVERTIDA;
        case '\n': return NUEVA_LINEA;
        default:   return OTRO;
    }
}

// Tabla de transiciones TT[estado][claseChar]
Estado TT[N_ESTADOS][N_CLASES] = {
    //   '          "                /             *               \            \n           otro
    {caracter,    cadena,       casiComentario,  fuera,         fuera,         fuera,       fuera},      // fuera
    {cadena,      fuera,        cadena,          cadena,        escapeCadena,  cadena,      cadena},     // cadena
    {fuera,       caracter,     caracter,        caracter,      escapeChar,    caracter,    caracter},   // caracter
    {cadena,      cadena,       cadena,          cadena,        cadena,        cadena,      cadena},     // escapeCadena
    {caracter,    caracter,     caracter,        caracter,      caracter,      caracter,    caracter},   // escapeChar
    {caracter,    cadena,       unaLinea,        multiLinea,    fuera,         fuera,       fuera},      // casiComentario
    {unaLinea,    unaLinea,     unaLinea,        unaLinea,      unaLinea,      fuera,       unaLinea},   // unaLinea
    {multiLinea,  multiLinea,   multiLinea,      casiFinMulti,  multiLinea,    multiLinea,  multiLinea}, // multiLinea
    {multiLinea,  multiLinea,   fuera,           multiLinea,    multiLinea,    multiLinea,  multiLinea}  // casiFinMulti
};

// Tabla de acciones TA[estado][claseChar]
Accion TA[N_ESTADOS][N_CLASES] = {
    //   '                    "                    /                  *                  \                  \n                 otro
    {escribirCaracter,   escribirCaracter,   hacerNada,        escribirCaracter, escribirCaracter,   escribirCaracter,   escribirCaracter},  // fuera
    {escribirCaracter,   escribirCaracter,   escribirCaracter, escribirCaracter, escribirCaracter,   escribirCaracter,   escribirCaracter},  // cadena
    {escribirCaracter,   escribirCaracter,   escribirCaracter, escribirCaracter, escribirCaracter,   escribirCaracter,   escribirCaracter},  // caracter
    {escribirCaracter,   escribirCaracter,   escribirCaracter, escribirCaracter, escribirCaracter,   escribirCaracter,   escribirCaracter},  // escapeCadena
    {escribirCaracter,   escribirCaracter,   escribirCaracter, escribirCaracter, escribirCaracter,   escribirCaracter,   escribirCaracter},  // escapeChar
    {escribirConBarra,   escribirConBarra,   hacerNada,        hacerNada,        escribirConBarra,   escribirConBarra,   escribirConBarra},  // casiComentario
    {hacerNada,          hacerNada,          hacerNada,        hacerNada,        hacerNada,          escribirCaracter,   hacerNada},         // unaLinea
    {hacerNada,          hacerNada,          hacerNada,        hacerNada,        hacerNada,          hacerNada,          hacerNada},         // multiLinea
    {hacerNada,          hacerNada,          escribirEspacio,  hacerNada,        hacerNada,          hacerNada,          hacerNada}          // casiFinMulti
};

int buffer_char = 0; // para guardar en buffer

void ejecutar_accion(Accion accion, int c) {
    switch (accion) {
        case escribirCaracter:
            putchar(c);
            break;
        case escribirEspacio:
            putchar(' ');
            break;
        case escribirConBarra:
            putchar('/');
            putchar(c);
            break;
        case hacerNada:
            // No hace nada
            break;
        default:
            break;
    }
}

int main(void) {
    Estado estado = fuera;
    int c;

    while ((c = getchar()) != EOF) {
        ClaseChar clase = clasificar_char(c);
        Accion accion = TA[estado][clase];
        ejecutar_accion(accion, c);
        estado = TT[estado][clase];
    }

    return 0;
}