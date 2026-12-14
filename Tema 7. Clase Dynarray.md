# Tema 7. Clase Dinarray

analizaremos la implementación de una plantilla de clase Dynarray<> que represente matrices unidimensionales de objetos almacenadas en la
memoria libre. Todos los objetos en el contenedor pertenecerán a un mismo tipo.

## 7.2. Inicializacion vs asignación

- Inicialización. omitimos deliberadamente los detalles relacionados con la inicialización de objetos a partir de otros ya existentes

```c++
Complex<double> x{1.0,2.0}, // x = (1,2)
y{x}; // y = (1,2) también; equivalente a: auto y =
x;
```

- Asignación: Operación distinta consiste en la asignación de objetos en la forma siguiente:

```c++
Complex<double> x{1.0,2.0}, // x = (1,2)
y{3.0,4.0}; // y = (3,4)
y = x;
```
La diferencia respecto al primer código consiste en
que el objeto ya inicializado cuyo valor original es eliminado con el fin de almacenar una
copia exacta de x.

Esto es posible porque existen dos funciones miembro inline public especiales definas es la clase.

Un constructor copia, que permite inicializar un objeto copiando la
representación de otro dado
```c++
template<typename T> inline
Complex<T>::Complex(Complex<T> const&);
```

Un operador de asignación copia, que permite copiar la representación de un
objeto dado en otro ya existente

```c++
template<typename T> inline
Complex<T>& Complex<T>::operator=(Complex<T> const&);
```

```Complex<double> y = x;``` implica una inicialización, invocándose al constructor copia y no al
operador de asignación. En ese sentido, la sentencia es equivalente a ```Complex<double> y{x};```

# 5.3. Estructura Dynarray<>

plantilla de clase Dynarray<> que encapsule
matrices dinámicas unidimensionales (de tamaño fijo) con elementos de tipo genérico T.
Siguiendo la técnica RAII, un constructor de la clase será el encargado de asignar la
memoria dinámica, mientras que el destructor la liberará.

```c++
template<typename T> // el parámetro T debe ser un tipo
class Dynarray {
std::size_t size_; // número de elementos en el array
T* first_; // puntero al primer elemento en el array
public:
// definiciones de tipos:
using value_type = T;
using const_reference = T const&;
using reference = T&;
using const_iterator = T const*;
using iterator = T*;
using const_reverse_iterator =
std::reverse_iterator<const_iterator>;
using reverse_iterator =
std::reverse_iterator<iterator>;
using size_type = std::size_t;
// constructores:
Dynarray(size_type size = 0); //
constructor #1
Dynarray(size_type size, const_reference val); //
constructor #2
// destructor:
~Dynarray();
};
```
## 5.4. Constructores y destructores

De ser size mayor que cero, el constructor asigna un espacio en memoria
suficiente para almacenar dicho número de elementos de tipo T. Si n es cero, first es inicializado como puntero nulo.

```c++
template<typename T> inline
Dynarray<T>::~Dynarray(size_type size = 0)
: size_{size}, first_{(size_)? new T[size_] : nullptr}
{ }
```

Construye una matriz con size copias del valor val ofreciendo la garantía fuerte ante
excepciones. En primer lugar, este segundo constructor delega en el primero la
inicialización de una matriz de tamaño size para, a continuación, realizar las copias a
través de un bucle for

```c++
template<typename T> inline
Dynarray<T>::~Dynarray(size_type size, const_reference val)
: Dynarray{size}
{
try {
for (std::size_t i = 0; i < size_; ++i)
first_[i] = val;
}
catch (...) {
delete[] first_;
throw;
}
}
```

## 5.5. Semantica de copia

## 5.6. Resto de la interfaz publica
```c++
#include <cstddef>
#include <initializer_list>
#include <iterator>
#include <limits>
#include <memory>
#include <new>
#include <stdexcept>
#include <type_traits>
#include <utility>
template<typename T>
class Dynarray {
std::size_t size_;
T* first_;
void rangeCheck(size_type i) const
{
if (i >= size)
throw std::out_of_range{"Out of range index"};
}
public:
// typedefs:
using value_type = T;
using const_reference = T const&;
using reference = T&;

using const_iterator = T const*;
using iterator = T*;
using const_reverse_iterator =
std::reverse_iterator<const_iterator>;
using reverse_iterator =
std::reverse_iterator<iterator>;
using size_type = std::size_t;
// construcción/copia/destrucción:
Dynarray(size_type size = 0)
: size_{size}, first_{(size_)? new T[size_] : nullptr}
{ }
Dynarray(size_type size, const_reference val)
: Dynarray{size}
{
try {
for (std::size_t i = 0; i < size_; ++i)
first_[i] = val;
}
catch (...) {
delete[] first_;
throw;
}
}
Dynarray(Dynarray<T> const& d)
: Dynarray{d.size()}
{
try {
for (std::size_t i = 0; i < size_; ++i)
first_[i] = d.first_[i];
}
catch (...) {
delete[] first_;
throw;
}
}
Dynarray<T>& operator=(Dynarray<T> const& d)
{
// copy-and-swap idiom (strong exception safety guarantee):
Dynarray<T> tmp{d};
std::swap(size_,tmp.size_);
std::swap(first_,tmp.first_);
return *this;
}
~Dynarray() { delete[] first_; } // destructor
// iteradores:
const_iterator begin() const { return first_; }
iterator begin() { return first_; }
const_iterator end() const { return first_ +
size_; }
iterator end() { return first_ +
size_; }
const_iterator cbegin() const { return first_; }
const_iterator cend() const { return first_ +
size_; }
const_reverse_iterator rbegin() const
{ return
const_reverse_iterator{cend()}; }
reverse_iterator rbegin() { return
reverse_iterator{end()}; }
const_reverse_iterator rend() const
{ return
const_reverse_iterator{first_}; }
reverse_iterator rend() { return
reverse_iterator{first_}; }
const_reverse_iterator crbegin() const
{ return
const_reverse_iterator{cend()}; }
const_reverse_iterator crend() const
{ return
const_reverse_iterator{first_}; }
// capacidad:
size_type size() const noexcept { return size_; }
bool empty() const noexcept { return size_ == 0; }
// acceso a elementos:
const_reference operator[](size_type i) const { return
first_[i]; }
reference operator[](size_type i) { return
first_[i]; }
const_reference at(size_type i) const { rangeCheck(i); return
first_[i]; }
reference at(size_type i) { rangeCheck(i); return
first_[i]; }
// modificadores:
void swap(Dynarray& d) noexcept
{
std::swap(size_,d.size_);
std::swap(first_,d.first_);
}
};
```

## 5.7. Funciones begin() y end(). Bucles for basados en rango
Las funciones miembro públicas begin() y end() permiten iterar a través de la matriz
unidimensional en el sentido habitual, desde el primer elemento al último. 
La función begin() retorna un iterador que apunta al primer elemento de la matriz,
mientras que end() lo hace a un hipotético elemento de tipo value_type posterior a la
última entrada de la matriz.
Las versiones constantes de
dichas funciones, invocables para matrices constantes, retornan punteros a elementos
constantes, de modo que la matriz no pueda modificarse.
sí operan también, por definición, cbegin() y cend(), si bien estas funciones pueden
ser invocadas para objetos no constantes. Las funciones rbegin() y rend() (así como
crbegin() y crend()) permiten iterar la matriz en orden inverso.

Sentencia de control for basada en
rango:

```c++
Dynarray<int> d{0,1,2,3,4};
for (auto x : d)
std::cout << x << ' '; // output: 0 1 2 3 4
std::cout << std::endl;
for (auto& x : d)
x *= 2;
```

- La sentencia for (auto x : d) Realiza una copia
de cada elemento (se habla entonces de acceso por valor)
- Si la copia de las entradas de la matriz fuese una operación costosa y no fuese necesario modificar sus valores, convendría tomar
referencias a elementos constantes, for (auto const&
x : d) (acceso por referencia constante).  Una referencia puede ser más costosa que una copia.
- la forma for (auto& x : d) (acceso por referencia) es una referencia no-constante de cada
elemento de la matriz con el fin de poder modificar su valor.