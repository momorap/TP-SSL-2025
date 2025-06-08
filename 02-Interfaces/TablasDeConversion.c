#include "Conversion.h"
#include <stdio.h>

void PrintTablas (double,double,double);
void PrintTablaCelsius (double,double,double);
void PrintTablaFahrenheit (double,double,double);
void PrintFilas (double,double,double,double (*conversion)(double));
void PrintFila (double,double);

int main(){
    double lower, upper, step;

    printf("Ingrese valor inicial de la tabla: ");
    scanf("%lf",&lower);
    printf("Ingrese valor final de la tabla: ");
    scanf("%lf",&upper);
    printf("Ingrese el incremento de la tabla: ");
    scanf("%lf",&step);
    
    PrintTablas(lower,upper,step); //ImprimirLasTablas
}

void PrintTablas (double lower,double upper,double step){
    printf("-----------------------------------------------------\n");
    printf("Conversion de temperaturas de Celsius a Fahrenheit\n");
    printf("-----------------------------------------------------\n");
    PrintTablaCelsius(lower,upper,step);

    printf("-----------------------------------------------------\n");
    printf("Conversion de temperaturas de Fahrenheit a Celsius\n");
    printf("-----------------------------------------------------\n");
    PrintTablaFahrenheit(lower,upper,step);
}

void PrintTablaCelsius (double lower,double upper,double step){
    PrintFilas(lower,upper,step,Fahrenheit);
}

void PrintTablaFahrenheit (double lower,double upper,double step){
    PrintFilas(lower,upper,step,Celsius);
}

void PrintFilas (double lower,double upper,double step,double (*conversion)(double)){
    for (double valor = lower; valor <= upper; valor = valor + step)
        PrintFila(valor, conversion(valor));
}

void PrintFila (double entrada, double salida){
    printf("%6.1f\t%6.1f\n", entrada, salida);
}