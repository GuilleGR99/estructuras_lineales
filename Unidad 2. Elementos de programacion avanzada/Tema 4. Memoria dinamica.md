# 1. Espacio de memoria virtual
Todo proceso tiene asociado un espacio en memoria virtual gestionado por el sistema oeprativo en cooperacion con hardware especifico de la CPU (concretamente la unidad de manejo de memoria, memory management unit, (MMU)
La arquitectura x86-64 define un espacio vitual con directiones de 64 bits, de los cuales las implementaciones actuales habilitan solo los 48 bits menos significativos para direccionamiento.
Esto implica un espacio maximo de 256 TiB (2^48 bytes.) de espacio virtual. En comparacion con los 4 GiB (2^32 bytes) de la arquitectura x86, de un maximo terico de 16EiB (2^64 bytes.)

La figura 1 muestra la estructura simplificada del espacio de memoria asigando a un proceso en una plataforma de 64 bits, dividio en area de proposito definido.

![alt text](image.png)

- .text: contiene instrucciones ejecutables
- .data: contiene variables estaticas inicializadas
- . bss variables estaticas sin inicializar 
- free store: area de memoria libre. Su tamaño varia en tiempo de ejecución en función del uso de '''new''' y ´´´delete´´´.
- Memory mapping: Region de memoria intermedia que contiene el codigo y los datos de de las bibliotecas compatidas entre procesos.
- User stack: empleada para la ejecución de funciones.Su tamaño varia de forma dinamica a lo largo de la ejecución del programa. Lo hace segun el esquema LIFO. 
- kernel: el nucleo del sistema operativo. Es decir, la parte del OS que siempre reside en memoria. Responsable de facilitar el acceso seguro al hardware de la computadora.

# 2. Paginación
El espacio de memoria vitual se divide es diferentes paginas virtuales. La memoria fisica se divide en marcos de pagina de igual tamaño.
El sistema operativo transfiere las paginas del priceso a los marcos de pagina libres en memoria princial segun sea necesario. Siguiendo un control en la asignación de las direcciones de memoria fisica.
De esta forma multiples procesos, muchos de los cuales son mas extensos que la propia memoria fisica pueden de esta forma ejecutarse simultaneamente.

El proceso de paginación simplifica la gestión de la memoria. Por ejemplo, el sistema puede alojar bloques contiguos de memoria virtual en bloques desperdigados aleatoriamente en la memoria principal.
El sistema operativo puede tambien direccionr multiples procesos a las mismas pagians de memoria fisica con el fin de permisit la compartición de bibliotecas y el nucleo del sistema.

![alt text](image-1.png)

# 3. Pila del usuario (user stack)
En un procesador x86-64, el registro %rsp (stack pointer) referencia en todo momento a la cabecera de la pila del usuario. Para alojar/desalojar memoria en la misma basta con aumentar/disminuir el valor de la misma.

La llamada a una función introduce por lo general un nuevo marco de pila en la pila del usuario, disminuyendo el valor del registro %rsp. Supongamos que una funcion f() invoca a otra función g(). En primer lugar se introduce en el marco de f() la direccion de retorno donde el programa debe continuar su ejecución tras finalizar g(). Se crea entonces un nuevo marco de pila para g(), donde se almacenan copias de los valores contenidos en los registros no volatiles que vayan a emplearse, los arargumentos y las variables locales que no puedan contenerse directamente en los registros Y/o los argumentos para las fucniones invocadas posteriormente por g(). Al finalizar la ejecución de g(), el puntero de pila sera incrementado hasta su valor original.S

![alt text](image-2.png)

Con caracter general, el puntero de pila permanece estatico a lo largo del cuerpo de una función. Lo que permite su suo como referencia para recorrer la pila en combinación conmetadatos geenrados por el compilador y almacenados en el ejecutable. En contraste con la arquitectura x86, pues no es necesaria la utilización del marco %ebp (frame pointer) para referenciar el fondo de la pila.

El modo de empelo de funcioamiento de la pila, que sigue el esquema LIFO es determinista. La reutilización constante de la ila tiende a mantenerla activa en la memoria cache de la CPU, por lo que el acceso a sus datos es eficiente.

## 4.1 Errores comunes en la gestion de la pila de usuario.
Existen dos errores comunes de software en la gestión de la pila.
- Si el uso de memoria sobrepasa el tamaño maximo permitido para la pila (stack overflow) se producira una violación de acceso (segmentation fault). Lo que conduciria a una interrupción del proceso. Esto puede ocurrir al agotar los recursos de la pila por almacenar en ella variables de gran tamaño o durante el uso de algoritmos recursivos profundos.

- Sobreescribir un array mas alla de su cota superior puede corromper la pila. Esta situación es evitable si se hace una de las tecnicas de programación propias de C++. Por ejemplo empleando la plantilla std::array<> y su función miembro at() con control de acceso.

# 5. Punteros
Un puntero es una variable que almacena la dirección en memoria de otro objeto. Por ello, el espacio ocupado en memoria por un puntero coincide con el numero de bytes necesario para especificar una dirección de memoria (4 bytes en x86, 8 bytes en x86-64). La sintaxis para la definición de un puntero es:
```c++
int n = 0;
int* p = &n;
```
p es un puentero de tipo int*, es decir un puntero a un objeto de tipo entero. ```&n``` permite acceder a la direccion de n en memoria.
Para acceder al objeto referenciado por un puntero se usa ```*```.

El valor de del objeto tambien puede ser modificado a traves del puntero.
*p = 1 //anten n = 0, ahora n = 1

La variable q es un punetero a un entero constante. 
```
int const* q = &n
```

# 6. Punteros - Estructuras de datos

 Consideremos un puntero que apunte a una estructura o clase.

´´´
struct Student {
    std::string name;
    double grade_1, grade_2, grade_3;
    double average() const { 
        return (grade_1 + grade_2 + grade_3)/3.0; 
    }
};

Student s{"James Kerry",6.0,8.0,9.5};
Student* p = &s;
´´´
Para acceder aun miembro cualquiera de la estructura se haria de la siguiente forma:
```
(*p).grade_2 = 8.5;
(*p).average()
```
La sintaxis anterior se puede simplificar con el operador fleca (->)
```
p->.grade = 8.5;
p->.average();
```

# 7. Puntero nulo
Un puntero sin asignar no referencia a un objeto valido por lo que su desreferencia causara un comportamiento indefinido del proceso (undifined behavior)
```
int* p; //puntero no inicializado
std::cout << *p; //undefined behavior
```
Puede indicarse que un puntero no apunta a un objeto valido.
```
int* p = nullptr;
```

# 8. Memoria libre
C++ permite la asignación dinamica de meoria en el sector libre (free store). En contraste con el lojamiento de variables locales en la pial de usuario. El tiempo de vida de los objetvos alojados dinamicamente no se encuentra limitado al ambito en el que fueron creados. 

Al emplear ```* p = new X{/* arguments */};```
El codigo generado por el compilador es equivalente a:
```c++
X* p;
{
// alojamos sizeof(X) bytes en el free store
// (se lanza std::bad_alloc si se produce un fallo en el alojamiento):
void* loc = operator new(sizeof(X)); //
//(A)
try {
// construimos el objeto X en el espacio reservado:
::new(loc) X{/* argumentos */}; //
//(B)
p = static_cast<X*>(loc); // asignamos el puntero si la
construcción tiene éxito
}
catch (...) { // si se lanza una excepción durante la construcción...
operator delete(loc); // liberamos la memoria reservada
//(C)
throw; // y relanzamos la excepción
//(D)
}
}
```
Se invoca operator new para asignar un bloque de como minimo sizeof(X) bytesde extensión (A). Si no existe suficiente espacio en memoria se notifica el error mediante una excepción de tipo std::bad_alloc. Si la operacion tiene exito, la operación retorna un puntero no nulo al bloque de memoria. En dicha dirección se construye el objeto de tipo X (B). Si la operación falla se libera el espacio en memoria.

De forma analoga ```X* p = new X[n];```
Aloja una matriz unidimensional de n objetos en la memoria libre. El codigo equivale a:
```c++
X* p;
{
auto loc = static_cast<X*>(operator new[](n*sizeof(X)));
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
Si ocurre una excepció durante la construcción de una de los objetos de la matriz unidimensional (A), todos los objetos construidos satisfactoriamente con anterioridad serian destruidos (B). Despues se liberaria la memoria asignada para la matriz (C) y se remitiria la expectión (D).

[!note]
Al usar ```X* p = new X[n];``` con una clase X definida por el usuario, los n objetos son inicializados por detecto mediante el constructor de la clase ```X::X()```. De ser un tipo primitivo lo elementos no son inicializados por defecto, salvo que se indique de la siguiente forma ```int* p = new int[n]{}```.

# 9. Expresiones delete

La variables de retorno de una expresión ```new``` es un puntero al tipo de objeto construido. Dicho puntero es una variable local, por ello su duración de almacenamiento finaliza al concluir el ambito en que fue definida. Esto no ocurre con el objeto referenciado, que seguira almacenado en memoria libre hasta ser destruido explicitamente mediante la expresión ```delete```. Esto puede dar lugar a fugas de memoria.

![alt text](image-3.png)

```
{
X* p = new X;
}
// el puntero ya no existe pero el objeto en memoria al que referenciaba si lo hace y ya no es accesible.

```
Estas fugas de memoria deben se evitadas haciendo uso de tecnicas modernas de programación como punteros inteligentes
```c++
X* p = new X;
// ...
delete p;
```
Equivale a:
```c++
X* p = new X;
if (p != nullptr){
    p->~X(); //se llama al destructor de X
    operator delete(p); // se desaloja el espacio en memoria
}
```
Si el puntero es no nulo, se invoca el destructor de la clase para el objeto y se libera la memoria ocupada por este.

# 10. Fragmentación de la memoria libre
En la mayoria de los compiladores de C++, el alojamiento dinamico de memoria en el espacio de memoria libre (mediante new y delete), esta implementado alrededor de las funciones malloc() y free(), propias de C. Por cada nueva petición de lamacenamiento, el sistema debe realizar una busqueda de un bloque en memoria sin utilizar de un tamaño igual o superior al solicitado. Si no existe espacio suficiente se produce una excepción std::bad_alloc.

El modo en que la memoria libre se fragmenta tras el uso de expresiones new/delete y los problemas que esto conlleva.
Existe un bloque de 12 KiB. Al comienzo esta vacio. Despues es alojado por tres objetos de 4 KiB. El espacio del primer y ultimo objeto son liberados. De forma que un objeto de 8 KiB no podria ser alojado pese a existir memoria suficiente.

El correcto diseño de la aplicación es critico para la mitigación de la fragmentación de la memoria virtual. 

# 11. Aritmetica de punteros.
Una expresión de tipo new devuelve un puntero al objeto alojado en memoria libre.
```c++
Student* p = new Student{"Guillermo", 5,5,5};
```
El puntero p alojado en la pila apunta a un objeto de itpo Student alojado en memoria libre.
Es posible crear una matriz unidimensional de objetos de tipo Student, ubicados en bloques consecutivos de memoria libre a traves de la expresión new[]:
```c++
Student* p = new Student[100];
```
Cada uno de los objetos anteriores en la matriz es inicializado por defecto mediante el constructos por defecto de la estructura Student. El puntero p referencia el primer objeto de la matriz, mientras el puntero p+i representa el elemento i-esimo de la matriz.

![alt text](image-4.png)

[!note]
La modificación de un atributo del quinto elemento seria: 
```c++
(*(p+4)).grade_1 = 5;
(p+4)->.grade_1 = 5; \\Equivalente
```
Atendiendo a que la dirección en p es el inicio de la matriz puede emplearse la indexación habitual
```c++
p[4].grade_1 = 5;
```

# 12. Resumen

Se ha analizado la estructura tipica del espacio de memoria virtual asignado a cualquier proceso. Concretamente:
- User stack: empleada para la ejecución de funciones y el almacenamient de sus variables locales. Su tamaño varia dinamicamente a lo largo de la ejecución. Sigue el esquema LIFO.
- Memoria libre (free store): memoria de gran tamaño. Su tamaño varia en tiempo de ejecución por el uso de expresiones new y delete. Se emplea para almecenar objetos pesados en memoria y/o estructuras de datos que cambian dinamicamente de tamaño durante la ejecución.