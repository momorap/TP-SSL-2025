# Trabajo Práctico N°4: DCL

## Consigna

El objetivo del trabajo es construir un analizador léxico (scanner) y un analizador sintáctico (parser) capaces de interpretar declaraciones del lenguaje C, para luego, haciendo uso de los mismos, traducirlas a Lenguaje Natural como se ejemplifica en el libro "El Lenguaje de programación C" de Kernighan & Ritchie en la sección 5.12 "Declaraciones complicadas".

> El scanner debe poder detectar y categorizar correctamente tokens al leer declaraciones en lenguaje C. El parser debe tomar esos tokens generados por el scanner y verificar que cumplan con las reglas gramaticales establecidas en el LF especificado.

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
Gramaticalmente nosotros tomaremos:

- Un identificador válido cuando comienza con una letra (mayúscula o minúsucula) o un guón bajo (_) y es seguido por más letras, guiones bajos o números.

- Un dígito cuando es un número o varios.

- Un operador cuando es un corchete izquierdo ([), un corchete derecho (]), un paréntesis izquierdo (() un paréntesis derecho ()), o un asterísco (*).

- Un punctuator si es un punto y coma (;).

Para el funcionamiento del parser se hizo lo siguiente:

- Al leer un asterísco se pone "puntero a"

- Si se lee un tipo de dato y luego no hay un identificador, se lanza un error que dice "error: nombre o (dcl) esperado en la declaración de: 'nombre del identificador'"
- Al leer un paréntesis izquierdo:
  - Si luego se lee un paréntesis derecho se pone "funcion que regresa"
  - Si no ocurre lo anterior o si luego se lee un declarador pero falta un paréntesis derecho, se lanza un error que dice "error: falta ) en la declaración de: 'nombre del identificador'"

- Al leer un corchete izquierdo:
  - Si se lee un número seguido de un corchete derecho se pone "arreglo de 'número' "
  - Si se lee un corchete derecho se pone "arreglo de"
  - Si no ocurre ningna de las anteriores e lanza un error que dice "error: falta ] en la declaración de: 'nombre del identificador'"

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
  
- El valor de tokens se trabaja como un int. El valor -1 representa un valor nulo usado para tokens de operadores o palabras claves, mientras que un valor entero representa un valor numerico en el caso de un token de tipo TK_NUMBER o el index correspondiente en la tabla de identificadores para un token de tipo TK_IDENT.

- Se utiliza un archivo de testeo llamado "testeo.c" el cual se puede modificar; o también, se puede modificar el path del test a usar en el makefile.

- Cuando se realiza el testParser, se utiliza por defecto la última versión guardada del path indicado en el makefile
