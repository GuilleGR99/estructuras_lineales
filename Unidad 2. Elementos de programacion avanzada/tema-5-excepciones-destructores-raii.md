# Tema 5. Excepciones, destructores y técnicas RAII

## 5.1. Presentación

Cuando se crea un objeto de una clase, el constructor invocado establece el conjunto de propiedades que deben respetarse independientemente del estado del objeto (invariantes).

Al finalizar el tiempo de vida de un objeto, el destructor de la clase a la que pertenece se invoca automáticamente. La técnica RAII (*Resource Acquisition Is Initialization*) es una forma de adquirir y liberar recursos. Esta técnica establece que el destructor de la clase debe encargarse de liberar los recursos gestionados por un objeto al final de su vida útil.

Esto contrasta claramente con los mecanismos de recolección de basura disponibles en otros lenguajes de programación. La recolección de basura (en sus modalidades *mark-sweep* o *mark-compact*) se ha demostrado ciertamente innecesaria para la mayor parte de los programas (bien) escritos en C++, aunque facilitaría la implementación de estructuras de datos altamente concurrentes.

## 5.2. Destructores

Solo puede declararse un destructor por clase. Si no se declara explícitamente, el compilador genera un destructor por defecto.

> **Nota:** Los subobjetos se destruyen automáticamente en orden inverso al de su construcción, mediante sus respectivos destructores.

```cpp
class X : /* clases base de X */ {
    // datos miembro
public:
    // ...
    ~X()
    {
        // cuerpo del destructor
        // ...
    }
    /*
     * Punto de inicio de la secuencia de destrucción (ISO C++11 12.4.8):
     * (a) destruir los datos miembro no estáticos de X;
     * (b) destruir las clases base directas de X.
     *
     * Las clases base y los datos miembro se destruyen en orden inverso
     * al de su construcción.
     */
};
```

## 5.3. Duración del almacenamiento

La siguiente tabla indica el tiempo de vida de una variable según su tipo de duración de almacenamiento.

| Duración de almacenamiento | Tipo de variable | Finalización del tiempo de vida |
| :---: | :--- | :--- |
| Estática | Declarada en un *namespace* (global) o con `static` o `extern` | Al terminar la ejecución del programa |
| Automática | Variable local | Cuando el flujo del programa abandona el ámbito de ejecución en el que se creó la variable |
| Dinámica | Memoria asignada dinámicamente durante la ejecución del programa mediante una expresión `new` | Al alcanzar una expresión `delete` |
| *Thread-local* | Declarada con `thread_local` | Al finalizar la ejecución del hilo en el que se declaró la variable |

## 5.4. Excepciones

Las excepciones son el mecanismo para informar de errores que ocurren durante la ejecución del programa.

Una función que no puede completar satisfactoriamente su tarea debe informar del error lanzando una excepción mediante una expresión `throw`.

El código que realice una llamada a dicha función debe encerrarse en un bloque `try-catch` para manejar las excepciones.

Al lanzarse una excepción dentro de un bloque `try-catch`, el control del flujo se transfiere desde el punto de lanzamiento hasta la primera cláusula `catch` que pueda manejarla. Al alcanzarse dicha cláusula, todos los objetos con almacenamiento automático que se hayan creado desde el inicio del bloque `try` se destruyen en orden inverso a su creación.

Si la excepción se produce durante la construcción de un objeto compuesto por subobjetos, se llamará a los destructores de los subobjetos que se hayan construido correctamente antes de que se lance la excepción.

## 5.5. Garantías ante excepciones

Al implementar algoritmos y estructuras de datos en C++, deben tenerse en cuenta las garantías que se ofrecen a los usuarios en caso de que se produzca una excepción. Pueden distinguirse tres tipos fundamentales de garantías:

| Garantía | Descripción |
| :--- | :--- |
| Básica | Se respetan los invariantes de todos los objetos y se evitan las fugas de recursos. Esto permite seguir utilizando los objetos después de que se produzca la excepción. |
| Fuerte | Si ocurre una excepción durante la ejecución de una operación, el programa vuelve al estado anterior a la ejecución de dicha operación. |
| *Nothrow* | La operación no lanza excepciones bajo ninguna circunstancia. |

## 5.6. Técnicas para evitar fugas de memoria

Existen varias formas de evitar las fugas de memoria, es decir, que una excepción impida liberar la memoria de un objeto dinámico.

- Uso de `try-catch`.
- Uso de la técnica RAII (más idiomática).

### 5.6.1. Uso de `try-catch`

El código comprendido entre la declaración de un objeto dinámico y su eliminación se encierra en un bloque `try-catch`. La excepción se captura y, en el bloque `catch`, se liberan los recursos.

> Si el operador `new[]` no encontrara memoria suficiente para asignarla en (A), se lanzaría una excepción de tipo `std::bad_alloc`. Ante tal eventualidad, permitimos sencillamente que la excepción se propague fuera de la función, sin necesidad de realizar operaciones adicionales (no existiría una fuga de memoria, pues la asignación no habría llegado a completarse).

### 5.6.2. Uso de técnicas RAII

El recurso debe quedar representado por un objeto local cuyo destructor se encargue de liberarlo. El constructor de la clase adquiere memoria dinámica para la matriz mediante una expresión `new`, y su destructor la libera mediante una expresión `delete`.

Si se lanza una excepción una vez creada la matriz, el destructor de la clase será invocado durante el desenredo de la pila. Asimismo, si no se produce ninguna excepción, el destructor de la clase será llamado automáticamente al salir del ámbito en el que se definió el objeto.

## 5.7. Resumen

En este tema hemos analizado el funcionamiento del destructor de una clase, responsable de liberar automáticamente los recursos que aún gestione un objeto cuando finaliza su tiempo de vida.

La técnica RAII es una solución idiomática en C++ que permite escribir código seguro frente a excepciones.

Esta técnica se aplica a cualquier tipo de recurso, ya sea un fichero, un *mutex* (programación concurrente), un *socket* (*networking*), etc. Este tratamiento homogéneo de los recursos en C++ contrasta con el de otros lenguajes de programación orientados a objetos, en los que deben distinguirse claramente los mecanismos de recolección de basura y los bloques `try-catch-finally`.
