# Trabajo 02 - Interfaces

## Objetivos
Aplicar el uso de interfaces y módulos.
Construir un programa formado por más de una unidad de traducción.
Comprender el proceso de traducción o Build cuando intervienen varios archivos fuente.
Aplicar el uso de Makefile.

## Temas
Makefile
Archivos header (.h).
Funciones.
Pruebas unitarias.
assert.
Interfaces e Implementación.
Tipo de dato double

## Problema
Se necesita una tabla que presente las temperaturas Celsius convertidas en Fahrenheit, y otra en el sentido opuesto.

## Solución
Desarrollar un programa que imprima dos tablas de conversión, una de Fahrenheit a Celsius y otra de Celsius a Fahrenheit.

## Tareas
1) Escribir el Makefile.
2) Escribir Conversion.h
3) Escribir ConversionTest.c
4) Escribir Conversion.c
5) Escribir TablasDeConversion.c

## Restricciones
Las dos funciones públicas deben llamarse Celsius y Fahrenheit.
Utilizar assert.
Utilizar const o constexpr y no define.
Utilizar for con declaración (C99).

## Productos
readme.md
Makefile
Conversion.h
ConversionTest.c
Conversion.c
TablasDeConversion.c.


## Notas importantes
Realizamos pruebas comentando (desactivando) distintas partes del makefile, particularmente las de conversionTest, para ver si seguía funcionando. En efecto, seguían funcionando partes del makefile siempre y cuando estemos llamando a un target que no requiera de los elementos desactivados en sus recetas, por ejemplo, "make run" funciona sin los tests.
Algo a destacar que aprendimos de estas pruebas es como los targets son bastante útiles y versátiles, pero también como se nota la pérdida de expresividad de los comandos para ver que partes estábamos ejecutando particularmente
