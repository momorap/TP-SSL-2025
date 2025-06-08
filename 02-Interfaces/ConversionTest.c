#include "Conversion.h"
#include <stdio.h>
#include <assert.h>
#include <math.h>

int main() {
    const double EPSILON = 0.01;

    // Fahrenheit a Celsius
    assert(fabs(Celsius(32.0) - 0.0) <= EPSILON);
    assert(fabs(Celsius(212.0) - 100.0) <= EPSILON);
    assert(fabs(Celsius(98.6) - 37.0) <= EPSILON);

    // Celsius a Fahrenheit
    assert(fabs(Fahrenheit(0.0) - 32.0) <= EPSILON);
    assert(fabs(Fahrenheit(100.0) - 212.0) <= EPSILON);
    assert(fabs(Fahrenheit(-40.0) - (-40.0)) <= EPSILON); // caso especial

    printf("Todos los tests pasaron correctamente.\n");
}