#include "Conversion.h"
#include <assert.h>
#include <math.h>

int main() {
    const double EPSILON = 0.01;

    // Fahrenheit a Celsius
    assert(fabs(Celsius(32.0) - 0.0) <= EPSILON);
    assert(fabs(Celsius(212.0) - 100.0) <= EPSILON);
    assert(fabs(Celsius(-31.0) - (-35.0)) <= EPSILON);

    // Celsius a Fahrenheit
    assert(fabs(Fahrenheit(0.0) - 32.0) <= EPSILON);
    assert(fabs(Fahrenheit(100.0) - 212.0) <= EPSILON);
    assert(fabs(Fahrenheit(-17.0) - 1.4) <= EPSILON);

    // Caso especial
    assert(fabs(Celsius(-40.0) - (-40.0)) <= EPSILON); 
    assert(fabs(Fahrenheit(-40.0) - (-40.0)) <= EPSILON);
}