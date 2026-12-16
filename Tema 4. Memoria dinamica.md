# 1. Espacio de memoria virtual

Todo proceso tiene asociado un espacio de memoria virtual, gestionado por el sistema operativo en colaboración con hardware específico de la CPU, concretamente la unidad de gestión de memoria (*Memory Management Unit*, MMU).

La arquitectura x86-64 define un espacio de direcciones virtuales de 64 bits. Sin embargo, las implementaciones actuales habilitan únicamente los 48 bits menos significativos para el direccionamiento.

Esto permite disponer de un espacio máximo de 256 TiB (\(2^{48}\) bytes), frente a los 4 GiB (\(2^{32}\) bytes) de la arquitectura x86 de 32 bits. El máximo teórico de un espacio de direcciones de 64 bits sería de 16 EiB (\(2^{64}\) bytes).

La figura 1 muestra una estructura simplificada del espacio de memoria virtual asignado a un proceso en una plataforma de 64 bits, dividido en áreas con distintas funciones.

![Estructura del espacio de memoria virtual](/img/espacio_memoria_virtual.png)

- **`.text`:** contiene las instrucciones ejecutables del programa.
- **`.data`:** contiene las variables estáticas inicializadas.
- **`.bss`:** contiene las variables estáticas no inicializadas.
- **Free store:** área de memoria dinámica. Su uso varía durante la ejecución en función de las operaciones `new` y `delete`.
- **Memory mapping:** región de memoria que contiene el código y los datos de las bibliotecas compartidas entre procesos.
- **User stack:** se utiliza durante la ejecución de las funciones. Su tamaño varía dinámicamente a lo largo de la ejecución del programa y sigue el esquema LIFO.
- **Kernel:** núcleo del sistema operativo. Es la parte del sistema que permanece residente en memoria y se encarga, entre otras funciones, de facilitar el acceso seguro al hardware.

# 2. Paginación

El espacio de memoria virtual se divide en páginas. Por su parte, la memoria física se divide en marcos de página del mismo tamaño.

El sistema operativo asigna las páginas de los procesos a los marcos libres de la memoria principal según sea necesario, manteniendo el control de la correspondencia entre las direcciones virtuales y físicas.

De esta forma, pueden ejecutarse simultáneamente múltiples procesos, incluso cuando sus necesidades de memoria superan la capacidad de la memoria física disponible.

La paginación simplifica la gestión de la memoria. Por ejemplo, permite alojar bloques contiguos de memoria virtual en bloques dispersos de la memoria principal.

Además, el sistema operativo puede hacer que varios procesos utilicen las mismas páginas físicas para compartir bibliotecas y partes del núcleo del sistema.

![Esquema de paginación](./img/esquema_paginacion.png)

# 3. Pila del usuario (*user stack*)

En un procesador x86-64, el registro `%rsp` (*stack pointer*) apunta en todo momento a la parte superior de la pila del usuario. Para reservar o liberar espacio en ella, basta con incrementar o decrementar el valor del registro.

La llamada a una función suele introducir un nuevo marco de pila (*stack frame*), haciendo que el valor de `%rsp` disminuya. Supongamos que una función `f()` invoca a otra función `g()`.

En primer lugar, se almacena la dirección de retorno, que indica dónde debe continuar la ejecución del programa cuando finalice `g()`. A continuación, se crea un nuevo marco de pila para `g()`. En él se almacenan, entre otros datos, las copias de los registros no volátiles que vayan a utilizarse, los argumentos y las variables locales que no puedan mantenerse directamente en registros, así como los argumentos necesarios para las funciones que invoque `g()`.

Cuando `g()` finaliza, el puntero de pila recupera su valor anterior.

![Esquema de la pila del usuario](./img/esquema_pila_usuario.png)

En general, el puntero de pila permanece estable durante el cuerpo de una función. Esto permite utilizarlo como referencia para acceder a los datos de la pila, junto con los metadatos generados por el compilador y almacenados en el ejecutable.

A diferencia de lo que sucede en la arquitectura x86, en x86-64 no es necesario utilizar el registro `%ebp` (*frame pointer*) para referenciar la base del marco de pila.

El funcionamiento de la pila sigue un esquema LIFO (*Last In, First Out*) y es determinista. Además, su reutilización frecuente favorece que permanezca activa en la memoria caché de la CPU, lo que permite acceder a sus datos de forma eficiente.

## 3.1. Errores comunes en la gestión de la pila del usuario

Existen dos errores habituales relacionados con la gestión de la pila:

- **Desbordamiento de pila (*stack overflow*):** si el uso de memoria supera el tamaño máximo permitido para la pila, puede producirse una violación de acceso (*segmentation fault*) y finalizar el proceso. Esto puede ocurrir al almacenar variables de gran tamaño en la pila o al ejecutar algoritmos con una recursividad demasiado profunda.
- **Escritura fuera de los límites de un array:** acceder a posiciones que superan los límites del array puede corromper la pila. Para evitar este problema, pueden utilizarse herramientas de C++ como `std::array` y su método `at()`, que comprueba los límites de acceso.

# 4. Punteros

Un puntero es una variable que almacena la dirección de memoria de otro objeto. Por tanto, el espacio que ocupa un puntero depende del tamaño de las direcciones de memoria: 4 bytes en x86 y 8 bytes en x86-64.

La sintaxis para declarar un puntero es la siguiente:

```cpp
int n = 0;
int* p = &n;
```

`p` es un puntero de tipo `int*`, es decir, apunta a un objeto de tipo entero. El operador `&` permite obtener la dirección de memoria de `n`.

Para acceder al objeto apuntado se utiliza el operador de desreferenciación `*`. También es posible modificar el valor del objeto a través del puntero:

```cpp
*p = 1; // Antes, n = 0; ahora, n = 1
```

También podemos declarar un puntero a un entero constante:

```cpp
int const* q = &n;
```

En este caso, no se puede modificar el valor de `n` a través de `q`.

# 5. Punteros y estructuras de datos

Consideremos un puntero que apunta a una estructura o clase:

```cpp
struct Student {
    std::string name;
    double grade_1, grade_2, grade_3;

    double average() const {
        return (grade_1 + grade_2 + grade_3) / 3.0;
    }
};

Student s{"James Kerry", 6.0, 8.0, 9.5};
Student* p = &s;
```

Para acceder a un miembro de la estructura a través del puntero, podemos utilizar la siguiente sintaxis:

```cpp
(*p).grade_2 = 8.5;
(*p).average();
```

Esta sintaxis puede simplificarse mediante el operador flecha (`->`):

```cpp
p->grade_2 = 8.5;
p->average();
```

# 6. Puntero nulo

Un puntero no inicializado no referencia a ningún objeto válido. Desreferenciarlo provoca un comportamiento indefinido (*undefined behavior*):

```cpp
int* p; // Puntero no inicializado
std::cout << *p; // Comportamiento indefinido
```

Para indicar explícitamente que un puntero no apunta a ningún objeto, podemos inicializarlo con `nullptr`:

```cpp
int* p = nullptr;
```

# 7. Memoria libre

C++ permite asignar memoria dinámica en el área denominada *free store*. A diferencia de las variables locales, que normalmente se almacenan en la pila del usuario, la vida útil de los objetos alojados dinámicamente no está limitada al ámbito en el que se crean.

Al utilizar una expresión como:

```cpp
X* p = new X{/* argumentos */};
```

El código generado por el compilador es conceptualmente equivalente a:

```cpp
X* p;
{
    // Reservamos sizeof(X) bytes en el free store.
    // Se lanza std::bad_alloc si falla la reserva.
    void* loc = operator new(sizeof(X)); // (A)

    try {
        // Construimos el objeto X en el espacio reservado.
        ::new(loc) X{/* argumentos */}; // (B)

        // Asignamos el puntero si la construcción tiene éxito.
        p = static_cast<X*>(loc);
    }
    catch (...) {
        // Si se produce una excepción durante la construcción,
        // liberamos la memoria reservada.
        operator delete(loc); // (C)
        throw; // (D)
    }
}
```

Se invoca `operator new` para reservar un bloque de memoria de, al menos, `sizeof(X)` bytes (A). Si no hay suficiente memoria disponible, se lanza una excepción de tipo `std::bad_alloc`.

Si la reserva tiene éxito, se construye un objeto de tipo `X` en la dirección obtenida (B). Si la construcción falla, se libera la memoria reservada (C) y se vuelve a lanzar la excepción (D).

De forma análoga, la expresión:

```cpp
X* p = new X[n];
```

reserva memoria para una matriz unidimensional de `n` objetos en el *free store*. Su funcionamiento es conceptualmente equivalente a:

```cpp
X* p;
{
    auto loc = static_cast<X*>(operator new[](n * sizeof(X)));
    auto i = std::size_t{};

    try {
        for (; i < n; ++i)
            ::new(static_cast<X*>(loc + i)) X{}; // (A)

        p = loc;
    }
    catch (...) {
        for (auto j = std::size_t{}; j < i; ++j)
            (loc + j)->~X(); // (B)

        operator delete[](loc); // (C)
        throw; // (D)
    }
}
```

Si se produce una excepción durante la construcción de uno de los objetos de la matriz (A), se destruyen todos los objetos que se habían construido correctamente con anterioridad (B). Después, se libera la memoria reservada para la matriz (C) y se vuelve a lanzar la excepción (D).

> [!note]
> Al utilizar `X* p = new X[n];` con una clase `X` definida por el usuario, los `n` objetos se inicializan mediante el constructor por defecto de `X` (`X::X()`).
>
> En cambio, los tipos primitivos no se inicializan automáticamente con esta expresión. Para inicializarlos a cero, puede utilizarse `int* p = new int[n]{}`.

# 8. Expresiones `delete`

Una expresión `new` devuelve un puntero al objeto construido. El puntero puede ser una variable local, por lo que su tiempo de vida termina al salir del ámbito en el que se declaró. Sin embargo, el objeto al que apunta continúa alojado en la memoria libre hasta que se destruye explícitamente mediante `delete`.

Si se pierde el acceso al objeto sin liberarlo, se produce una fuga de memoria (*memory leak*).

![Ejemplo de fuga de memoria](/img/fuga_memoria.png)

```cpp
{
    X* p = new X;
}
// El puntero deja de existir, pero el objeto al que apuntaba
// sigue en memoria y ya no es accesible.
```

Para evitar las fugas de memoria, es recomendable utilizar técnicas modernas de C++, como los punteros inteligentes. Cuando se utilizan punteros ordinarios, es necesario liberar explícitamente la memoria:

```cpp
X* p = new X;
// ...
delete p;
```

La expresión anterior equivale conceptualmente a:

```cpp
X* p = new X;

if (p != nullptr) {
    p->~X();              // Se invoca el destructor de X.
    operator delete(p);  // Se libera la memoria reservada.
}
```

Si el puntero no es nulo, se invoca el destructor del objeto y se libera la memoria que ocupa.

# 9. Fragmentación de la memoria libre

En muchos entornos de C++, la asignación dinámica de memoria mediante `new` y `delete` se implementa utilizando mecanismos relacionados con las funciones `malloc()` y `free()` de C.

Por cada solicitud de memoria, el gestor debe buscar un bloque libre de tamaño igual o superior al solicitado. Si no puede satisfacer la petición, se produce una excepción `std::bad_alloc`.

La fragmentación aparece cuando los bloques libres de memoria quedan separados por bloques que siguen ocupados. Esto puede impedir que se atienda una solicitud de memoria aunque la suma del espacio libre sea suficiente.

Por ejemplo, supongamos que disponemos de un bloque de 12 KiB inicialmente vacío. Se alojan en él tres objetos de 4 KiB y, posteriormente, se liberan el primero y el último. Aunque quedan 8 KiB libres en total, están separados por el objeto que continúa ocupando el bloque central. Por tanto, no sería posible alojar un objeto que necesitase un bloque contiguo de 8 KiB.

Un diseño adecuado de la aplicación es importante para reducir la fragmentación de la memoria.

# 10. Aritmética de punteros

Una expresión `new` devuelve un puntero al objeto alojado en la memoria libre:

```cpp
Student* p = new Student{"Guillermo", 5, 5, 5};
```

El puntero `p`, almacenado normalmente en la pila, apunta a un objeto de tipo `Student` alojado en la memoria libre.

También es posible crear una matriz unidimensional de objetos `Student` en posiciones consecutivas de memoria mediante la expresión `new[]`:

```cpp
Student* p = new Student[100];
```

Cada objeto de la matriz se inicializa mediante el constructor por defecto de `Student`. El puntero `p` referencia el primer elemento, mientras que `p + i` apunta al elemento situado en la posición `i`.

![Aritmética de punteros](/img/aritmetica_punteros.png)

> [!note]
> Para modificar un atributo del quinto elemento, podemos utilizar la aritmética de punteros:
>
> ```cpp
> (*(p + 4)).grade_1 = 5;
> (p + 4)->grade_1 = 5; // Equivalente
> ```
>
> Como `p` apunta al inicio de la matriz, también podemos utilizar la indexación habitual:
>
> ```cpp
> p[4].grade_1 = 5;
> ```

# 11. Resumen

En este tema se ha analizado la estructura típica del espacio de memoria virtual asignado a un proceso. En particular, se han estudiado dos áreas:

- **Pila del usuario (*user stack*):** se utiliza durante la ejecución de las funciones y para almacenar sus variables locales. Su tamaño varía dinámicamente durante la ejecución y sigue el esquema LIFO.
- **Memoria libre (*free store*):** se utiliza para alojar objetos cuya vida útil debe gestionarse dinámicamente y estructuras de datos cuyo tamaño puede variar durante la ejecución. Su uso depende de las operaciones `new` y `delete`.
