# Trabajo Práctico N°4: DCL

## Consigna

El objetivo del trabajo es construir un analizador léxico (scanner) capaz de detectar y categorizar correctamente tokens que lea en declaraciones del lenguaje C.
El scanner trabaja sobre el nivel léxico, identificando y separando los lexemas/tokens necesarios para el análisis posterior.

## Aclaraciones de consigna
Para simplificar el trabajo, las especificaciones e implementación del scanner no tendran en cuenta los siguientes aspectos del lenguaje C:

✓ Sufijos de literales numericos (Ej: 10L, 10U, 10ULL, etc)

✓ Representacion de numeros como octales o hexadecimales

✓ Expresiones. Esto como consecuencia también remueve inicializaciones y operadores como +, ++, -, etc.

✓ Calificadores de tipo (const, volatile, restrict, _Atomic)

✓ Structs, unions y typedef para los tipos de datos


## Resolución

### Especificación


#### Autómata finito

M = (Q, q₀, Σᵢ,  T) [4-upla]

- Q  = {Inicio, Iden, Numero, Operador}

- q₀ = Inicio 

- Σᵢ = ASCII

- T  : Transiciones

- TT : Tabla de Transiciones de la forma Q x Σᵢ -> Q

- C = {a..z, A..Z, _}

- d = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9}

- O = { ( , [ , ) , ] ,  ;  , * }



| TT             | C          | d          | O              | 
|----------------|------------|------------|----------------|
| Inicio         | Iden       | Numero     | Operador       | 
| Iden           | Iden       | Iden       | -              | 
| Numero         | -          | Numero     | -              | 





#### Lenguaje natural


#### RegEx
```regex
identificador     --> ([a-zA-Z_][a-zA-Z_\d]*)
digito            --> (\d+)
operador          --> ([\(\)\[\]\*])
punctuator        --> (;)
```

#### Gramática
```
unidadDeTraduccion:
            declaracion |
            unidadDeTraduccion declaracion

declaracion:
            identificador dcl ;

dcl:
            opcional *'s direct-dcl

direct-dcl:
            identificador
            (dcl)
            direct-dcl()
            direct-dcl[tamaño opcional]
  
identificador:
            alpha |
            identificador alpha |
            identificador digito

operador: uno de
            ( ) [ ] *

punctuator:
            ;

alpha: uno de
            _ a b c d e f g h i j k l m
              n o p q r s t u v w x y z
              A B C D E F G H I J K L M
              N O P Q R S T U V W X Y Z

digito: uno de
            0 1 2 3 4 5 6 7 8 9
```

## Levantar el TP
```
$ cd 04-dcl
$ make testParser
```

### Consideraciones del trabajo:
- Al obtener tokens de identificadores o numerales, se toma como máximo los primeros 63 caracteres significativos de estos, de tener más caracteres estos son truncados.

- Se utiliza un archivo de testeo llamado "testeo.c" el cual se puede modificar; o también, se puede modificar el path del test a usar en el makefile.

- Cuando se realiza el testParser, se utiliza por defecto la última versión guardada del path indicado en el makefile
