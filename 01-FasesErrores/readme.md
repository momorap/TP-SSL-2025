# Trabajo 01 - Fases de Traduccion y Errores

## Tareas:
1) Encontramos los siguientes comandos que permiten limitar el inicio y fin de las fases de traducción en el compilador gcc:
   * gcc -E main.c -o main.i [Preprocesado: C→ I]
   * gcc -S main.i -o main.s: [Compilado: I → S]
   * gcc -c archivo.s -o archivo.o [Ensamblado: S → O]
   * ld main.o objeto.o  -o main.exe [Linkeado: O → Ejecutable]

2) Se encuentra al final del documento el listado de comandos utilizados en los pasos y los errores, advertencias y resultados que estos arrojaron. 


## Secuencia de pasos
1. Preprocesador
   
   b)  Para empezar, cabe destacar que se logró preprocesar el archivo .c, a pesar de los errores que presenta el código. Analizamos y descubrimos que se incluyen líneas de código que definen funciones, así como también líneas que inician con un “#”, las cuales aprendimos que le dan información al compilador para que en el caso de que haya errores éste pueda comunicar de dónde provienen. También verificamos como, al final del archivo .i, se encuentra el código original, legible y donde se reemplazaron los comentarios por espacios.
   
   d) Se declara un prototipo de la función printf que recibe un carácter al cual apunta un puntero fijo, este apuntará constantemente a esa misma dirección física. También, el prototipo podrá recibir una cantidad variable de argumentos además del mencionado.
   
   e) La principal diferencia que encontramos entre hello3.c y hello3.i es el agregado de directivas del preprocesador en el hello3.i que controlan el flujo de origen.

2. Compilación
   
   c) El objetivo de este código consiste en llamar a la función printf a través de un Call. Para ello, almacena la cadena “La respuesta es %d\n” en el segmento de datos del proceso. Luego, se crea la función main donde se mueve el valor 42 a la pila y se ejecuta la función printf. Finalmente, se retorna vaciando la pila. Como resultado se obtiene una cadena de caracteres impresa en pantalla.

3. Vinculación
	
    c) Corregimos en el paso de hello4.c a hello5.c el uso de prontf a printf, permitiéndonos vincular con la librería estándar. Obtuvimos un archivo ejecutable que al ejecutarlo retorna “La respuesta es `<numero basura de la memoria>`”, esta respuesta tiene todo el sentido ya que nunca le especificamos a printf que valor ubicar en el lugar donde se le indica colocar un valor entero decimal.

4. Corrección de bug
   
   a) El ejecutable generado por hello6.c cumple satisfactoriamente con la consigna (Mostrar por pantalla “La respuesta es 42”)

5. Remoción de prototipo
    
    b) Se respondieron las preguntas y se planteo la conclusion de su funcionamiento en VII.
    
    I. Arroja dos warnings: warning: implicit declaration of function 'printf' y warning: incompatible implicit declaration of built-in function 'printf'. Sin embargo, desde otro entorno arrojó los mismo, pero el primer warning fue tratado como error.
    
    II. Un prototipo de función es una declaración del nombre, el tipo de parámetros que recibe, así como el tipo de dato que retorna una función, Se genera incluyendo una librería o escribiendo explícitamente el prototipo que se quiere declarar. 
    
    III. Si en C usamos una función, pero no la declaramos, se asume que retorna un entero y que puede recibir cualquier tipo de parámetros en cualquier orden. Esto es conocido como declaración implícita.
    
    IV. Según las especificaciones anteriores a C99, el compilador ante una llamada a una función la cual no tiene un prototipo declarado asume que la función recibe parámetros con tipos definidos y devuelve un variable de tipo entero. Si nos fijamos en las especificaciones post C99 este tipo de declaraciones implícitas están prohibidas. 
    
    V. Las principales implementaciones, es decir los compiladores, trabajan de acuerdo a especificaciones. Sin embargo, no de manera tan estricta ya que para algunas funciones bien conocidas determinadas se permite la declaración implícita.

    VI. Las funciones “built in” o función incorporada es un término que refiere a funciones que no se necesitan definir o incluir desde una librería externa en el código, sea porque las reconoce el compilador o ya se encuentra en la librería estándar, la cual es vinculada por defecto en algunos compiladores como gcc.
    
    VII. Concluimos que gcc tiene este comportamiento debido a la conveniencia que trae el definir la función implícitamente y el vincular automáticamente con la librería estándar incluso si no se le fue indicado, pues esta se ve incluida en la gran mayoría de códigos y posee las definiciones de las funciones más usadas. Es lógico pensar que un código que no incluya la librería estándar de C sea así porque esta fue olvidada antes que sea el caso que no se quiera vincular con la librería estándar a voluntad propia.
    Esto va en contra de las especificaciones de C, pero facilita el uso del compilador.


6. Compilación Separada: Contratos y Módulos

    b) Al compilar y vincular estos dos archivos obtenemos uno que al ejecutarlo retorna “La respuesta es 42”. Igualmente, para obtener este resultado tuvimos que deshabilitar el error de declaración implícita de función.
	
    c) Si eliminamos argumentos, por ejemplo la i, continúa funcionando pero en vez de imprimir el 42 devuelve un valor de una dirección basura del stack. En cambio, si  agregamos un argumento no cambia el resultado de la función.
	
    d) Punto anterior pero utilizando un contrato de interfaz en un archivo header.
    
     - IV) La principal ventaja es la de que ambos puedan conocer el nombre de la función, los tipos que recibe como parámetros y la cantidad de y lo que devuelve esa función. Esto ayuda al compilar principalmente a detectar errores como que faltaron argumentos a la hora de llamar a la función o se excede los argumentos que recibe la función de parte del consumidor, y por la parte del proveedor facilita la detección de errores del tipo conflicto de tipo sobre un parámetro que recibe la función. Como conclusión se puede decir que esto ayuda a que se cumpla con lo establecido en el archivo cabecera en dos unidades de traducción diferentes. 

***
### Bitácora de comandos:
---

1b) `gcc -E hello2.c -o hello2.i`
Generó hello2.i, un archivo preprocesado y no arrojó errores

2a) `gcc -S hello3.c -o hello3.s`
No se generó el archivo de assembler hello3.s, pues arrojó un error de declaración implícita de la función prontf, que hace alusión a la falta de declaración del prototipo prontf, así como también otro por la falta del cierre de llave, indicando que se esperaba una declaración o sentencia al final del input.

2b) `gcc -S hello4.c -o hello4.s`
Se pudo generar el archivo hello4.s, sin arrojar errores o warnings

2d) `gcc -c hello4.s -o hello4.o`
Se ensambló hello4.s y se obtuvo hello4.o codigo objeto

3a) `ld hello4.o -o hello4 -lc -dynamic-linker /lib64/ld-linux-x86-64.so.2 -L/lib64 -L/usr/lib64 -L/usr/lib/x86_64-linux-gnu -e hello4` Se intentó vincular hello4.o con la librería estandar pero arrojó error por una referencia no definida a "prontf"

3b) `gcc hello5.c -o hello5`
Nos permitió compilar hello5.c a su ejecutable, pudiendo vincular hello5.o con la librería estándar y generar .

4a) Se utilizaron los comandos de gcc, donde cada paso dio el resultado esperado desde hello6.c hasta su ejecutable.

5b) `gcc hello7.c -o hello7`
Uno de los compiladores arrojó el error:
```bash
hello7.c: In function 'main':
hello7.c:3:5: warning: implicit declaration of function 'printf' [-Wimplicit-function-declaration]
    3 |     printf("La respuesta es %d\n", i);
      |     ^~~~~~
hello7.c:1:1: note: include '<stdio.h>' or provide a declaration of 'printf'
  +++ |+#include <stdio.h>
    1 | int main(void){
hello7.c:3:5: warning: incompatible implicit declaration of built-in function 'printf' [-Wbuiltin-declaration-mismatch]
    3 |     printf("La respuesta es %d\n", i);
      |     ^~~~~~
hello7.c:3:5: note: include '<stdio.h>' or provide a declaration of 'printf'
```
Mientras que otro compilador permitio la compilación y generación del ejecutable dde hello7.c

6b) `gcc -Wno-implicit-function-declaration studio1.c hello8.c -o hello8`
> `-Wno-implicit-function-declaration` contiene una bandera para que se saltee el error por falta de declaracion de la funcion y permite la declaracion implicita, el resultado es el ejecutable de hello8.c


6d) `gcc studio2.c hello9.c -o hello9 ` compila ambos archivos .c y los linkea.


***
## [Crédito Extra]

Investigue sobre bibliotecas. ¿Qué son? ¿Se pueden distribuir? ¿Son portables? ¿Cuáles son sus ventajas y desventajas?. Desarrolle y utilice la biblioteca studio.

Una biblioteca es una coleccion de codigo que puede ser utilizado para cumplir una cierta tarea. Las principales ventajas son: mayor abstraccion de codigo (Las librerias proveen interfaces para que puedas interactuar con su codigo), reutilizacion de codigo, estandarizacion y desventajas podrian ser incrementa la complejidad, pueden ocurrir conflictos potenciales y puede tener error de dependencias. 

<u>Commandos para generar la libreria estática studio:</u>

1. `gcc -c studio2.c -o studio2.o`
2. `ar rcs studio.a studio2.o` 
3. Colocar en el directorio global de directorio de bibliotecas globales 

Para compilar con la libreria se realiza de la siguiente forma:

`gcc -lstudio2 hello9.c -o hello9`