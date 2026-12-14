# Tema 8. Clase Vector

el funcionamiento del método principal del vector, de nombre ```push back```, el cual introduce una copia de un elemento proporcionado como
argumento al fondo del vector, incrementando su tamaño en una unidad

## 8.1 Presentación

La estructura estándar std::vector<> se considera el contenedor dinámico por defecto
en el lenguaje C++. Esta representa una matriz unidimensional alojada en memoria
libre, cuyo tamaño puede aumentar o disminuir a conveniencia durante el tiempo de
ejecución de un programa

> Esta característica contrasta vivamente con la plantilla Dynarray<>, que
no permite modificar el número de elementos de la matriz una vez
establecido
>
>
> 

El hecho fundamental de que todos los elementos almacenados en el vector ocupen
bloques contiguos de memoria convierte a esta estructura en especialmente eficiente

## 8.2. Localidad
- Localidad espacial: Una vez se referencia una determinada dirección en memoria, es altamente probable que en breve se referencie una dirección próxima.
- Localidad temporal: Una vez se referencia una determinada dirección en memoria, es altamente probable que esta sea referenciada nuevamente en el futuro

una computadora hace uso de una jerarquía de memorias caché con el fin de reducir el tiempo de acceso a los datos residentes en memoria.

![alt text](image.png)

la caché de nivel k almacena copias de datos y/o instrucciones
contenidas en el nivel inmediatamente inferior k + 1. En particular, la caché de nivel
k es de extensión más reducida, pero de acceso más rápido, que el nivel k + 1. A modo
de ejemplo, la latencia de la memoria caché L1 es típicamente de un ciclo, mientras
que la del nivel L2 es de diez ciclos.

La memoria contenida en el nivel k + 1 se lee y se copia en el nivel inmediatamente
superior k en bloques de tamaño fijo
Así, cuando se requiere el uso de un objeto localizado en el nivel k + 1, este se busca
primeramente en el nivel superior k. De hallarse en este, la lectura puede realizarse
directamente desde el nivel k (cache hit). En
caso contrario (cache miss), el bloque que contenga al objeto en el nivel k + 1 deberá
copiarse enteramente en el nivel k.

Cuanto mayor es la localidad de la aplicación, más eficiente es, al reducirse el número de copias de bloques que debamos realizar desde un nivel
al inmediatamente superior. 
La clase estándar std::vector<> almacena sus elementos de manera secuencial (en direcciones
contiguas de memoria), por ello, cache-friendly. 
En la imagen inferior, se indica el uso de memoria según se emplee un vector o una lista.

![alt text](image-1.png)

![alt text](image-2.png)

## 8.3. Estructura interna del vector
Este contiene una serie de elementos almacenados en bloques contiguos de memoria, seguidos de un segmento adicional de memoria reservada donde poder introducir nuevos objetos. El puntero v_ señala al primer elemento almacenado en el vector, space_
señala al primer hueco libre que ocupar mediante una llamada a pushBack() y last_ señala a un hipotético elemento posterior al espacio reservado para el vector, marcando el fin de su capacidad.

![alt text](image-3.png)

```c++
template<typename T> // el tipo T debe poder construirse por defecto
class Vector {
    T* v_, // inicio de la secuencia de elementos contenidos en el vector
    * space_, // fin de la secuencia, inicio del espacio extra
    * last_; // fin de la capacidad asignada para el vector
    public:
        Vector() // genera un vector vacío
        : v_{new T[0]}, space_{v_}, last_{v_} { }
        ~Vector() { delete[] v_; } // destruye la matriz apuntada por v_
// resto de la interfaz pública...
};
```

## 8.4. Funcion pushBack()
pushBack(), de signatura void pushBack(T const& val) permite insertar elementos al fondo del vector.

-Si el vector tiene un hueco libre donde introducir al nuevo elemento, es decir, si los punteros space_ y last_ no referencian la misma dirección en memoria, realizaremos una copia del argumento val en la posición indicada por space_ e incrementaremos dicho puntero en una unidad.
- si los punteros space_ y last_ coincidiesen, debemos contemplar
dos posibilidades:
    - El vector se encuentra inicialmente vacío, siendo esta la primera vez que
    realizamos una operación pushBack. En tal caso, reservaremos espacio, no ya
    para un único elemento, sino para dos (el introducido con la operación pushBack recién invocada y uno futuro)
    - El vector contiene elementos, pero se ha agotado su capacidad actual. En tal
    caso, reservaremos un nuevo bloque de memoria libre cuya capacidad doble el
    tamaño actual del vector. Procederemos entonces a copiar el contenido de la
    matriz original en la nueva matriz para, una vez finalizado este proceso,
    destruir a la primera. Finalmente, reasignaremos convenientemente los
    punteros v_, space_ y last_ para que referencien las direcciones apropiadas en
    la nueva matriz e introduciremos la copia del argumento val en la posición
    señalada por space_.

## 8.5. Implementacion completa

```c++
template<typename T>
class Vector {
T* v_,
* space_,
* last_;
void checkRange(std::size_t i)
{
if (i >= size())
throw std::out_of_range{"Out of range index"};
}
public:
//-------------------------------------------------------------------
--------
// definiciones de tipos:
using value_type = T;
using reference = T&;
using const_reference = T const&;
using iterator = T*;
using const_iterator = T const*;
using size_type = std::size_t;
//-------------------------------------------------------------------
--------
// construcción/copia/destrucción:
Vector() // create an empty vector
: v_{new T[0]}, space_{v_}, last_{v_} { }
Vector(std::size_t size, value_type const& val)
: v_{new T[size]}, space_{v_ + size}, last_{space_}
{
try {
for (std::size_t i = 0; i < size; ++i)
v_[i] = val; // equivalente a: *(v_ + i) = val;
}
catch (...) {
delete[] v_;
throw;
}
}
Vector(Vector<T> const& other) // constructor copia
: v_{new T[other.size()]}, space_{v_ + other.size()},
last_{space_}
{
try {
for (std::size_t i = 0; i < other.size(); ++i)
v_[i] = other[i];
}
catch (...) {
delete[] v_;
throw;
}
}
Vector<T>& operator=(Vector<T> const& other) // operador de
asignación copia (copy-and-swap)
{
Vector<T> tmp{other};
std::swap(v_,tmp.v_);
std::swap(space_,tmp.space_);
std::swap(last_,tmp.last_);
return *this;
} // el vector original (almacenado en tmp) es destruido
automáticamente en este punto
~Vector() { delete[] v_; }
//-------------------------------------------------------------------
--------
// modificadores:
void pushBack(T const& val) // con garantía fuerte ante excepciones
{
if (space_ == last_) {
std::size_t sz = size(),
cp = (sz == 0)? 2 : 2*sz;
T* newBlock = new T[cp];
try {
for (std::size_t i = 0; i < sz; ++i)
newBlock[i] = v_[i];
}
catch (...) {
    delete[] newBlock;
throw;
}
delete[] v_;
v_ = newBlock;
space_ = newBlock + sz;
last_ = newBlock + cp;
}
*space_ = val;
++space_;
}
void popBack() // eliminación del elemento al fondo del vector (debe
existir al menos uno)
{
--space_;
*space_ = T{};
}
//-------------------------------------------------------------------
--------
// capacidad:
size_type size() const { return space_ - v_; }
size_type capacity() const { return last_ - v_; }
bool empty() const { return v_ == space_; }
//-------------------------------------------------------------------
--------
// acceso:
reference operator[](size_type i) { return v_[i]; }
const_reference operator[](size_type i) const { return v_[i]; }
reference at(size_type i) { checkRange(i); return v_[i];
}
const_reference at(size_type i) const { checkRange(i); return v_[i];
}
iterator begin() { return v_; }
const_iterator begin() const { return v_; }
iterator end() { return space_; }
const_iterator end() const { return space_; }
};
```
