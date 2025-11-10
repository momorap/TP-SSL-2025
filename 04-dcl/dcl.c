#include "parser.h"



int main(void) {
    SetSource(stdin);
    if (!Parseo()) {
        fprintf(stderr, "Errores detectados durante el parseo.\n");
        return 1;
    }
    return 0;
}