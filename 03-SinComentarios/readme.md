# Trabajo 03 - Máquinas de Estado  -  Sin Comentarios

Este trabajo está basado en el ejercicio 1-23 de K&R1988:

> Escriba un programa que remueva todos los comentarios de un programa C. Los comentarios en C no se anidan. No se olvide de tratar correctamente las cadenas y los caracteres literales

## Consigna

### Objetivo
El objetivo es diseñar una máquina de estado que remueva comentarios,
implementar dos versiones, e informar cual es la más eficiente mediante un
benchmark.

### Restricciones
• Primero diseñar y especificar la máquina de estado y luego derivar dos
implementaciones.

• Utilizar el lenguaje dot para dibujar los digrafos.

• Incluir comentarios de una sola línea (`//`).

• Considerar las variantes no comunes de literales carácter y de literales
cadenas que son parte del estándar de C.

• Diseñar el programa para que pueda invocarse de la siguiente manera:

`RemoveComments < Test.c > NoComments.c`

• Ninguna de las implementaciones debe ser la Implementación #1: estado
como variable y transiciones con selección estructurada.

• Indicar para la implementación cómo se representan los estados y cómo las
transiciones.

• Respetar la máquina de estado especificada, en cada implementación utilizar
los mismos nombres de estado y cantidad de transiciones.

• En el caso que sea necesario, utilizar `enum`, y no `define`.

• Diseñar el archivo `Makefile` para que construya una, otra o ambas
implementaciones, y para que ejecute las pruebas.

## Resolución

### Especificación de la máquina de estado:

M = (Q, q₀, Σᵢ, Σ₀, T) [5-upla]

- Q  = {fuera, cadena, caracter, escapeCadena, escapeChar, casiComentario, unaLinea, multiLinea, casiFinMulti}

- q₀ = fuera 

- Σᵢ = ASCII

- Σ₀ = {Escribir Caracter, Escribir Espacio, Guardar en Buffer, Escribir con Buffer, -}

- T  : Transiciones

- TT : Tabla de Transiciones de la forma Q x Σᵢ -> Q

- TA : Tabla de Acciones de la forma Q x Σᵢ -> Σ₀

| TT             | '          | "          | /              | *            | \            | \n         | Σᵢ - {", ', \, /, \n, *} |
|----------------|------------|------------|----------------|--------------|--------------|------------|--------------------------|
| fuera          | caracter   | cadena     | casiComentario | fuera        | fuera        | fuera      | fuera                    |
| cadena         | cadena     | fuera      | cadena         | cadena       | escapeCadena | cadena     | cadena                   |
| caracter       | fuera      | caracter   | caracter       | caracter     | escapeChar   | caracter   | caracter                 |
| escapeCadena   | cadena     | cadena     | cadena         | cadena       | cadena       | cadena     | cadena                   |
| escapeChar     | caracter   | caracter   | caracter       | caracter     | caracter     | caracter   | caracter                 |
| casiComentario | fuera      | fuera      | unaLinea       | multiLinea   | fuera        | fuera      | fuera                    |
| unaLinea       | unaLinea   | unaLinea   | unaLinea       | unaLinea     | unaLinea     | fuera      | unaLinea                 |
| multiLinea     | multiLinea | multiLinea | multiLinea     | casiFinMulti | multiLinea   | multiLinea | multiLinea               |
| casiFinMulti   | multiLinea | multiLinea | fuera          | multiLinea   | multiLinea   | multiLinea | multiLinea               |


| TA             | '                   | "                   | /                 | *                 | \                   | \n                  | Σᵢ - {", ', \, /, \n, *} |
|----------------|---------------------|---------------------|-------------------|-------------------|---------------------|---------------------|--------------------------|
| fuera          | Escribir Caracter   | Escribir Caracter   | Guardar en Buffer | Escribir Caracter | Escribir Caracter   | Escribir Caracter   | Escribir Caracter        |
| cadena         | Escribir Caracter   | Escribir Caracter   | Escribir Caracter | Escribir Caracter | Escribir Caracter   | Escribir Caracter   | Escribir Caracter        |
| caracter       | Escribir Caracter   | Escribir Caracter   | Escribir Caracter | Escribir Caracter | Escribir Caracter   | Escribir Caracter   | Escribir Caracter        |
| escapeCadena   | Escribir Caracter   | Escribir Caracter   | Escribir Caracter | Escribir Caracter | Escribir Caracter   | Escribir Caracter   | Escribir Caracter        |
| escapeChar     | Escribir Caracter   | Escribir Caracter   | Escribir Caracter | Escribir Caracter | Escribir Caracter   | Escribir Caracter   | Escribir Caracter        |
| casiComentario | Escribir con Buffer | Escribir con Buffer | -                 | -                 | Escribir con Buffer | Escribir con Buffer | Escribir con Buffer      |
| unaLinea       | -                   | -                   | -                 | -                 | -                   | Escribir Espacio    | -                        |
| multiLinea     | -                   | -                   | -                 | -                 | -                   | -                   | -                        |
| casiFinMulti   | -                   | -                   | Escribir Espacio  | -                 | -                   | -                   | -                        |

## Productos
```
03-SinComentarios
|-- Makefile
|-- readme.md
|-- RemoveComments.gv
|-- RemoveComments1.c
`-- RemoveComments2.c
```