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

Formalización:

M = (Q, Σ, T, q𞁜, F)

- Q  = {fuera, cadena, caracter, escapeCadena, escapeChar, casiComentario, unaLinea, multiLinea, casiFinMulti}

- q𞁜 = 

- Σᵢ = { Σ-{ , " , / ,  }

- Σₒ = {}

- F  = {}

- T  = {}


## Productos
```
03-SinComentarios
|-- readme.md
|-- RemoveComments.gv
|-- RemoveComments.c
`-- Makefile
```
