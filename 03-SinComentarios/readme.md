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

- Σ₀ = {escribirCaracter, escribirEspacio, escribirConBarra, hacerNada}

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
| casiComentario | caracter   | cadena     | unaLinea       | multiLinea   | fuera        | fuera      | fuera                    |
| unaLinea       | unaLinea   | unaLinea   | unaLinea       | unaLinea     | unaLinea     | fuera      | unaLinea                 |
| multiLinea     | multiLinea | multiLinea | multiLinea     | casiFinMulti | multiLinea   | multiLinea | multiLinea               |
| casiFinMulti   | multiLinea | multiLinea | fuera          | multiLinea   | multiLinea   | multiLinea | multiLinea               |



| TA             | '                   | "                   | /                 | *                 | \                   | \n                  | Σᵢ - {", ', \, /, \n, *} |
|----------------|---------------------|---------------------|-------------------|-------------------|---------------------|---------------------|--------------------------|
| fuera          | escribirCaracter    | escribirCaracter    | hacerNada 	     | escribirCaracter  | escribirCaracter    | escribirCaracter    | escribirCaracter         |
| cadena         | escribirCaracter    | escribirCaracter    | escribirCaracter  | escribirCaracter  | escribirCaracter    | escribirCaracter    | escribirCaracter         |
| caracter       | escribirCaracter    | escribirCaracter    | escribirCaracter  | escribirCaracter  | escribirCaracter    | escribirCaracter    | escribirCaracter         |
| escapeCadena   | escribirCaracter    | escribirCaracter    | escribirCaracter  | escribirCaracter  | escribirCaracter    | escribirCaracter    | escribirCaracter         |
| escapeChar     | escribirCaracter    | escribirCaracter    | escribirCaracter  | escribirCaracter  | escribirCaracter    | escribirCaracter    | escribirCaracter         |
| casiComentario | escribirConBarra    | escribirConBarra    | hacerNada         | hacerNada         | escribirConBarra    | escribirConBarra	 | escribirConBarra	        |
| unaLinea       | hacerNada           | hacerNada           | hacerNada         | hacerNada         | hacerNada           | escribirCaracter    | hacerNada                |
| multiLinea     | hacerNada           | hacerNada           | hacerNada         | hacerNada         | hacerNada           | hacerNada           | hacerNada                |
| casiFinMulti   | hacerNada           | hacerNada           | escribirEspacio   | hacerNada         | hacerNada           | hacerNada           | hacerNada                |

### Implementaciones

#### Implementación 1: Goto


#### Implementación 2: Tablas
En esta implementación, el estado actual se guarda en una variable, pero las transiciones se manejan a través de tablas.
Para esto se utilizan dos matrices:

- TT (Tabla de Transiciones): cada fila representa un estado de la ME y cada columna un tipo de símbolo de entrada. El valor que tiene cada celda indica a qué estado se pasa.

- TA (Tabla de Acciones): tiene la misma estructura que TT, pero en lugar del próximo estado, cada celda tiene la acción que se debe ejecutar al leer ese símbolo en ese estado.

Funciona de la siguiente manera: por cada caracter leído, primero se determina a qué tipo de símbolo pertenece, luego se busca en la TA la acción a realizar, se ejecuta, y finalmente se actualiza el estado usando la TT. Esto se repite hasta que no haya más caracteres para leer.

## Productos
```
03-SinComentarios
|-- benchmark.c
|-- Makefile
|-- readme.md
|-- RemoveComments.gv
|-- RemoveComments1.c
|-- RemoveComments2.c
|-- salidaDeTest.c
`-- test.c
```