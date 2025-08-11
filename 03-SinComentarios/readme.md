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

### Implementaciones:

#### Implementación 1: Goto
En la implementacion 1, se utiliza la estructura goto para navegar los estados a través de etiquetas. Subsecuentemente, se utiliza la estructura switch para representar los eventos que ocurren una vez se está dentro de un estado.
Las transiciones toman la definicion formal  
#### <p align="center">T : Qᵢ x Σᵢ -> Q₀ x Σ₀</p>  
Estas están representadas a través del conjunto de la etiqueta como el estado inicial Qᵢ, el `case` como el evento Σᵢ, las sentencias correspondientes a la acción Σ₀ y el `goto` como el estado de salida Q₀.
En el código:

```c
Qᵢ:
    switch(c=getchar()){
        case Σᵢ:
            Σ₀;
            goto Q₀;
        ...
    }
```
El funcionamiento de la implementacion 1 es el siguiente: Se comienza en el estado **q₀ = afuera**, dentro de cada **estado** se lee un caracter, con el cual se entra a una estructura de `switch` que determina que **transcición** debe ejecutarse, lo cual consiste de una o más sentencias como la **accion** seguidas de un `goto` que permite saltar hacia el siguiente **estado** que corresponda a través de sus respectiva etiqueta.

Respecto a esta implementación, ocurre una importante salvedad. Cuando la función `getchar()` devuelve EOF, se debe terminar el proceso de lectura del programa para evitar una iteración indefinida, pero como las lecturas ocurren dentro de cada estado, y como tal EOF puede aparecer dentro de cualquier estado, se tuvieron que agregar varios `case EOF: break;` que permiten salir de los estados para eventualmente llegar al `return` que finaliza el programa. Se quiere dejar en claro que no consideramos EOF como parte de Σᵢ, pues es un resultado de la implementacion práctica en C de la funcion de lectura, no un posible caracter a leer.

De este arreglo surge una excepcion, el caso donde el archivo termina en el estado casiComentario. En este caso, no se agregó un `case EOF: break;` para evitar perder la escritura del caracter `/` que corresponde. Esto lleva a que el archivo de salida de este escenario concluya con la secuencia `/EOF`, usualmente con EOF representado con un caracter de reemplazo `/�`. Se decidió que esta excepcion es aceptable ante la alternativa de aplicar acciones en un `case EOF:`, pues EOF no es un evento y no corresponde a una transición con acciones, o rediseñar la ME entera para tener en cuenta el EOF.


#### Implementación 2: Tablas
En esta implementación, el estado actual se guarda en una variable, pero las transiciones se manejan a través de tablas.
Para esto se utilizan dos matrices:

- TT (Tabla de Transiciones): cada fila representa un estado de la ME y cada columna un tipo de símbolo de entrada. El valor que tiene cada celda indica a qué estado se pasa.

- TA (Tabla de Acciones): tiene la misma estructura que TT, pero en lugar del próximo estado, cada celda tiene la acción que se debe ejecutar al leer ese símbolo en ese estado.

Funciona de la siguiente manera: por cada caracter leído, primero se determina a qué tipo de símbolo pertenece, luego se busca en la TA la acción a realizar, se ejecuta, y finalmente se actualiza el estado usando la TT. Esto se repite hasta que no haya más caracteres para leer.

### Benchmarks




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