# Tema 5. Excepciones, destrcutores y tecnicas RAII
## 5.1. Presentacion
Cuando se crea un objeto de una clase, el constructor invocado establece el conjunto de propiedades que deben de respetarse independientemente del estado del objeto (invariantes).

Al finalizar el tiempo de vida de un objetvo, el destructor de la clase al que pertenecees implicatamente invocado de forma automatica. La tecnica RAII (resource adquisition in initialization) es una forma de adquisicion y liberacion de recursos. Esta tecnica dicta que debe se rel destructuro de la clase el encargado de la liberacion de recursos de un objetvo al final de su vida.
esto contrasta claramente con los mecanismos de recolección de basura disponibles en
otros lenguajes de programación. La recolección de basura (en sus modalidades mark-
sweep o mark-compact) se ha demostrado ciertamente innecesaria para la mayor parte
de los programas (bien) escritos en C+ aunque facilitaria la implementcion de estructuras de datos altamente concurrentes.

## 5.2 Desctructores
Solo puede declararse un destructor por clase y de no declararse explicitamente el compilador genera un destructor por defecto.

> !Note
> La destrucción de subobjetos son destruidos
> automáticamente en orden inverso al de su 
> construcción a través de sus respectivos  
> destructores

```c++
class X : /* clases base de X */ {
// datos miembro
public:
// ...
~X()
{
// cuerpo del destructor
// ...
} /* Punto de inicio de la secuencia de destrucción (ISO
C++11 12.4.8):
(a) destruir datos miembro no-estáticos de X;
(b) destruir las clases bases directas de X;
Clases base y datos son destruidos en orden inverso a su
construcción */
};
```

## 5.3. Duración del almacenamiento
La siguiente tabla indica el tiempo de vida de una variable segun su tipo de duracion de almacenamiento

Duracion de almacenamiento | Tipo de variable | Finalizacion del tiempo de vida |
| :---: | :---: | :---: |
Estatica | Declarada es un namespace (global), static o extern | Al terminar la ejecución del programa |
Automatica | Local | Cuando el flujo de programa abandona el ambito de ejecución donde la variable fue creada |
Dinamica | Alojado dinamicamente durante la ejecucion del programa mediante una expresion ```new``` | Al alcanzar una expresion ```delete``` |
Thread-local | Declarada thread-local | Al finalizar la ejecución del hilo donde la variable fue declarada

## 5.4. Excepciones
Las expceciones son el mecanismo de información de errores ocurridos durante la ejecución del programa.
Una función que no puede completar satisfactoriamente su tarea debe de informar del error emitiendo una excepción a traves de una expresion ```throw```.
El codigo que realice una llamada a dicha funcion debe encerrarse en un bloque try-catch para manejar las excepciones.
Al emitirse una excepción dentro de un bloque try-catch, el control del flujo se
transfiere desde el punto de lanzamiento de la misma hasta la primera cláusula catch
que pueda manejarla. Al alcanzarse dicha cláusula, todos los objetos con
almacenamiento automático que hayan sido creados desde el inicio del bloque try son
destruidos en orden inverso a su creación
Si la excepción se produjese durante la construcción de un objeto que consta de
subobjetos, se llamará a los destructores de los subobjetos que hayan sido creados
satisfactoriamente antes de la emisión de la excepción

## 5.5. Garantias ante excepciones.
Al implementar algoritmos y estructuras de datos en C++ debe de tenerse en cuenta las garantias que se ofrecen a los usuarios en caso de que ocurra una expcepción. Puede distingirse tres tipos fundamentales de garantias:

Garantia basica | Se respetan los invariantes de todos los objetos y e evita la fuga de recursos. Esto permite el uso de los objetos con posteridad a la emisión de la excepción. |
Garantia fuerte | Si ocurre una excepción durante la ejecución de una operación el programa vuelve al estado anterior a la ejecución de la operación |
Garantia nothrow | La operación no emite excepciones bajo ninguna circunstancia

## 5.6 Tecnicas array

Existen varias formas para evitar las lagunas de memoria. Es decir, que una expcepción impida la liberacion de memoria de un objeto dinamico.

- Uso de try-catch
- Uso de tecnica RAII (mas idiomatica)

### 5.6.1. Uso de try-catch
El codigo entre la declaracion de un objeto dinamico y su eliminacion esta encerrado en un bloque try-catch. La excepción se atrapa y en el bloque chatch se liberan los recursos.

> Si el operador new[] no encontrara memoria suficiente para asignar en (A),
se emitiría una excepción de tipo std::bad_alloc. Ante tal eventualidad,
permitimos sencillamente que la excepción se propague fuera de la función
sin necesidad de realizar operaciones adicionales (no existiría fuga de
memoria, pues no habría terminado de adquirirse)

### 5.6.2. Uso de tecnicas RAII
El recurso debe quedar representado por
un objeto local cuyo destructor se encargue de su liberación. El constructor de la
clase adquiere memoria dinámica para la matriz mediante una expresión new y su
destructor la libera mediante una expresión delete.
De emitirse una excepción una vez creada la matriz, el destructor de la clase será invocado durante el desenredo de la pila. Asimismo, de no producirse emisión de excepciones el
destructor de la clase será llamado de forma automática al salir del ambito de definición del objeto.

## 5.7. Resumen

En este tema hemos analizado el modo de funcionamiento del destructor de una clase,
responsable de liberar de forma automática los recursos abiertos que aún se
encuentren gestionados por un objeto al finalizar su duración de almacenamiento.

La técnica RAII, es una solución idiomática en C++ que permite crear
código seguro ante excepciones.
Esta técnica afecta a cualquier tipo de recurso, sea este un fichero, mutex
(programación concurrente), socket (networking), etc. Este tratamiento homogéneo
de recursos en C++ contrasta con el de otros lenguajes de programación orientados a
objetos, en los que debe distinguirse claramente entre los mecanismos de recolección
de basura y los bloques try-catch-finally
