# Tema 7. Clase `Dynarray`

En este tema analizaremos la implementación de una plantilla de clase `Dynarray<>` que represente matrices unidimensionales de tamaño fijo, cuyos elementos se almacenan en la memoria dinámica. Todos los elementos del contenedor pertenecerán a un mismo tipo.

## 7.1. Inicialización frente a asignación

La inicialización y la asignación son dos operaciones diferentes.

- **Inicialización:** consiste en crear un objeto y establecer su valor inicial. Por ejemplo:

```cpp
Complex<double> x{1.0, 2.0}; // x = (1, 2)
Complex<double> y{x};        // y = (1, 2)
```

En este caso, `y` se inicializa a partir de `x` mediante el constructor de copia.

- **Asignación:** consiste en modificar el valor de un objeto que ya ha sido inicializado. Por ejemplo:

```cpp
Complex<double> x{1.0, 2.0}; // x = (1, 2)
Complex<double> y{3.0, 4.0}; // y = (3, 4)
y = x;                       // y = (1, 2)
```

La diferencia respecto al primer ejemplo es que `y` ya existía y tenía un valor. La asignación sustituye su valor por una copia del valor de `x`, sin crear un nuevo objeto.

Estas operaciones se implementan mediante dos funciones miembro especiales:

**Constructor de copia:** permite inicializar un objeto a partir de otro objeto del mismo tipo.

```cpp
template<typename T> inline
Complex<T>::Complex(Complex<T> const&);
```

**Operador de asignación de copia:** permite asignar a un objeto ya existente el valor de otro objeto del mismo tipo.

```cpp
template<typename T> inline
Complex<T>& Complex<T>::operator=(Complex<T> const&);
```

La expresión:

```cpp
Complex<double> y = x;
```

realiza una inicialización, por lo que invoca al constructor de copia y no al operador de asignación. En este sentido, es equivalente a:

```cpp
Complex<double> y{x};
```

## 7.2. Estructura de `Dynarray<>`

Implementaremos una plantilla de clase `Dynarray<>` que encapsule matrices dinámicas unidimensionales de tamaño fijo, cuyos elementos serán de tipo genérico `T`.

Siguiendo la técnica RAII, el constructor de la clase será el encargado de asignar la memoria dinámica, mientras que el destructor se encargará de liberarla.

```cpp
template<typename T> // El parámetro T debe ser un tipo.
class Dynarray {
    std::size_t size_; // Número de elementos del array.
    T* first_;         // Puntero al primer elemento del array.

public:
    // Definiciones de tipos:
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

    // Constructores:
    Dynarray(size_type size = 0);
    Dynarray(size_type size, const_reference val);

    // Destructor:
    ~Dynarray();
};
```

La clase almacena dos atributos privados:

- `size_`: indica el número de elementos de la matriz.
- `first_`: apunta al primer elemento de la matriz.

## 7.3. Constructores y destructor

El primer constructor reserva memoria dinámica para almacenar `size` elementos de tipo `T`. Si `size` es cero, `first_` se inicializa como puntero nulo (`nullptr`).

```cpp
template<typename T> inline
Dynarray<T>::Dynarray(size_type size)
    : size_{size},
      first_{(size_ != 0) ? new T[size_] : nullptr}
{ }
```

El segundo constructor construye una matriz con `size` copias del valor `val`, ofreciendo la garantía fuerte ante excepciones.

En primer lugar, delega en el primer constructor la inicialización de una matriz de tamaño `size`. A continuación, realiza las asignaciones mediante un bucle `for`.

```cpp
template<typename T> inline
Dynarray<T>::Dynarray(size_type size, const_reference val)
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

Si se produce una excepción durante las asignaciones, se libera la memoria reservada y se vuelve a lanzar la excepción. De esta forma, se evita una fuga de memoria.

El destructor libera la memoria dinámica reservada mediante `new[]`:

```cpp
template<typename T> inline
Dynarray<T>::~Dynarray()
{
    delete[] first_;
}
```

La expresión `delete[]` libera la memoria reservada para la matriz y ejecuta los destructores de sus elementos.

**Nota:** esta implementación reserva primero los elementos mediante `new T[size_]` y después les asigna el valor `val`. Por tanto, requiere que `T` sea un tipo construible por defecto y que permita la asignación por copia.

## 7.4. Semántica de copia

La clase debe implementar tanto el constructor de copia como el operador de asignación de copia para gestionar correctamente la memoria dinámica.

**Constructor de copia**

Crea una nueva matriz del mismo tamaño que la original y copia sus elementos:

```cpp
template<typename T>
Dynarray<T>::Dynarray(Dynarray<T> const& d)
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
```

Si se produce una excepción durante la copia, se libera la memoria reservada antes de volver a lanzar la excepción.

**Operador de asignación de copia**

Permite asignar el contenido de una matriz a otra que ya existe.

```cpp
template<typename T>
Dynarray<T>& Dynarray<T>::operator=(Dynarray<T> const& d)
{
    // Idioma copy-and-swap:
    // ofrece la garantía fuerte ante excepciones.
    Dynarray<T> tmp{d};

    std::swap(size_, tmp.size_);
    std::swap(first_, tmp.first_);

    return *this;
}
```

Esta implementación utiliza el idioma *copy-and-swap*:

1. Se crea una copia temporal de la matriz que se desea asignar.
2. Se intercambian los atributos de la matriz actual con los de la copia temporal.
3. Al finalizar la función, se destruye la variable temporal y se libera la memoria que anteriormente pertenecía al objeto asignado.

Si la construcción de la copia temporal falla, el objeto original permanece sin modificaciones. Por ello, se ofrece la garantía fuerte ante excepciones.

## 7.5. Resto de la interfaz pública

La interfaz pública de `Dynarray<>` proporciona operaciones para recorrer la matriz, consultar su tamaño, acceder a sus elementos e intercambiar su contenido.

```cpp
#include <cstddef>
#include <iterator>
#include <stdexcept>
#include <utility>

template<typename T>
class Dynarray {
    std::size_t size_;
    T* first_;

    void rangeCheck(size_type i) const
    {
        if (i >= size_)
            throw std::out_of_range{"Out of range index"};
    }

public:
    // Definiciones de tipos:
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

    // Construcción, copia y destrucción:
    Dynarray(size_type size = 0)
        : size_{size},
          first_{(size_ != 0) ? new T[size_] : nullptr}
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
        // Copy-and-swap:
        Dynarray<T> tmp{d};
        std::swap(size_, tmp.size_);
        std::swap(first_, tmp.first_);
        return *this;
    }

    ~Dynarray() { delete[] first_; }

    // Iteradores:
    const_iterator begin() const { return first_; }
    iterator begin() { return first_; }

    const_iterator end() const
    {
        return size_ ? first_ + size_ : first_;
    }

    iterator end()
    {
        return size_ ? first_ + size_ : first_;
    }

    const_iterator cbegin() const { return begin(); }
    const_iterator cend() const { return end(); }

    const_reverse_iterator rbegin() const
    {
        return const_reverse_iterator{cend()};
    }

    reverse_iterator rbegin()
    {
        return reverse_iterator{end()};
    }

    const_reverse_iterator rend() const
    {
        return const_reverse_iterator{begin()};
    }

    reverse_iterator rend()
    {
        return reverse_iterator{begin()};
    }

    const_reverse_iterator crbegin() const
    {
        return const_reverse_iterator{cend()};
    }

    const_reverse_iterator crend() const
    {
        return const_reverse_iterator{begin()};
    }

    // Capacidad:
    size_type size() const noexcept { return size_; }
    bool empty() const noexcept { return size_ == 0; }

    // Acceso a los elementos:
    const_reference operator[](size_type i) const
    {
        return first_[i];
    }

    reference operator[](size_type i)
    {
        return first_[i];
    }

    const_reference at(size_type i) const
    {
        rangeCheck(i);
        return first_[i];
    }

    reference at(size_type i)
    {
        rangeCheck(i);
        return first_[i];
    }

    // Modificadores:
    void swap(Dynarray& d) noexcept
    {
        std::swap(size_, d.size_);
        std::swap(first_, d.first_);
    }
};
```

La función `rangeCheck()` comprueba que el índice recibido se encuentra dentro de los límites de la matriz. Si el índice es inválido, lanza una excepción de tipo `std::out_of_range`.

La diferencia entre `operator[]` y `at()` es que este último realiza una comprobación de límites antes de acceder al elemento.

## 7.6. Funciones `begin()` y `end()`. Bucles `for` basados en rango

Las funciones miembro públicas `begin()` y `end()` permiten recorrer la matriz unidimensional desde el primer elemento hasta el último.

- `begin()` devuelve un iterador que apunta al primer elemento de la matriz.
- `end()` devuelve un iterador que apunta a la posición posterior al último elemento. Esta posición no representa un elemento válido y no debe desreferenciarse.

Las versiones constantes de estas funciones, invocables sobre matrices constantes, devuelven iteradores a elementos constantes. De este modo, no es posible modificar los elementos a través de dichos iteradores.

Las funciones `cbegin()` y `cend()` también devuelven iteradores constantes, pero pueden invocarse sobre objetos tanto constantes como no constantes.

Por otro lado, las funciones `rbegin()` y `rend()`, así como `crbegin()` y `crend()`, permiten recorrer la matriz en orden inverso.

**Bucles `for` basados en rango**

C++ permite recorrer los elementos de un contenedor mediante un bucle `for` basado en rango:

```cpp
Dynarray<int> d{5};

for (auto x : d)
    std::cout << x << ' ';

std::cout << std::endl;

for (auto& x : d)
    x *= 2;
```

Existen distintas formas de acceder a los elementos:

- `for (auto x : d)`: realiza una copia de cada elemento. Se trata de un acceso por valor.
- `for (auto const& x : d)`: accede a cada elemento mediante una referencia constante. Evita copiar los elementos y no permite modificarlos.
- `for (auto& x : d)`: accede a cada elemento mediante una referencia no constante, permitiendo modificar su valor.

El acceso mediante referencia constante suele ser conveniente cuando los elementos son costosos de copiar y no necesitamos modificarlos.
