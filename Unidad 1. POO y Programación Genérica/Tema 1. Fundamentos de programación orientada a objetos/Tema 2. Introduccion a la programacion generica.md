# 1. TAD genérico

Los TAD genéricos son tipos abstractos de datos que permiten crear especializaciones distintas en función de los parámetros proporcionados por el usuario.

Una aplicación habitual es la implementación de contenedores. El TAD genérico Lista<T> es una lista uniparamétrica de listas, todas ellas con las mismas operaciones, diferenciándose solo en el tipo de datos T contenidos.

Así se puede proporcionar una especificación algebraica unificada para listas que contienen datos de diferentes tipos.

En C++ pueden crearse tipos abstractos de datos genéricos mediante plantillas de clase.

## 1.1. Ejemplo TAD genérico Array<T,N>

Array<T,N> representa matrices unidimensionales de objetos de tipo T y longitud N.

```text
Array<T,N> TYPE
    SIGNATURE:
        PARAMETERS: T (data type), N (array’s length)
        VALUES: Natural, Boolean
        OPERATIONS:
            init: → Array
            at: Array x Natural → T // acceso al elemento especificado
            front: Array → T         // acceso al primer elemento
            back: Array → T          // acceso al último elemento
            size: Array → N          // longitud del array
            empty: Array → Boolean   // ¿está la matriz vacía?
    AXIOMS:
        VARIABLES:
            n ∈ Natural; a ∈ Array; t ∈ T
        EQUATIONS:
            at(a,n) = t, donde t es el elemento n-ésimo de la matriz
            size(a) = N
            empty(a) = TRUE si y sólo si N == 0
            front(a) = t, donde t es el elemento 0 de la matriz
            back(a) = t, donde t es el elemento (N-1)-ésimo de la matriz
```

## 2. Plantillas de clase en C++

El lenguaje C++ permite la introducción de tipos genéricos a través de plantillas de clase. El anterior ejemplo se implementaría de la siguiente forma.

```cpp
template<typename T, int N>
class Array {
    T matrix_[N];

public:
    Array() = default; // constructor por defecto

    // acceso:
    T& at(int idx) { return matrix_[idx]; }
    T const& at(int idx) const { return matrix_[idx]; }
    T& front() { return matrix_[0]; }
    T const& front() const { return matrix_[0]; }
    T& back() { return matrix_[N-1]; }
    T const& back() const { return matrix_[N-1]; }

    // capacidad:
    int size() const { return N; }
    bool empty() const { return (N==0); }
};
```

## 3. Plantillas de función

C++ permite también la introducción de plantillas de funciones. Funcionan como familias parametrizadas de funciones sobrecargadas, útil para la implementación de algoritmos genéricos.

Considerando una función para la obtención del mayor dato entre la comparación de dos de ellos del mismo tipo.

```cpp
template <typename T>
T const& max(const T& a, const T& b)
{
    return (a < b) ? b : a;
}
```

De esta forma no habrá que implementar una sobrecarga de la función para tipo de dato, sino que el compilador decidirá la versión de la plantilla en función de los argumentos pasados a la misma.

## 4. Ficheros de cabecera .hpp

Es posible declarar las funciones miembro de una plantilla de clase y extraer sus definiciones fuera de ella. Estas funciones son, a su vez, plantillas con la misma lista de parámetros que la clase.

```cpp
template<typename T, int N>
class Array {
    T matrix_[N];

public:
    Array() = default;

    T& at(int idx);
    T const& at(int idx) const;
    T& front();
    T const& front() const;
    T& back();
    T const& back() const;
    int size() const;
    bool empty() const;
};

template<typename T, int N> inline
T& Array<T,N>::at(int idx) { return matrix_[idx]; }

template<typename T, int N> inline
T const& Array<T,N>::at(int idx) const { return matrix_[idx]; }

template<typename T, int N> inline
T& Array<T,N>::front() { return matrix_[0]; }

template<typename T, int N> inline
T const& Array<T,N>::front() const { return matrix_[0]; }
```

## 5. Especializaciones de una plantilla de clase

Al compilar una declaración de la plantilla de clase Array<T,N>, el compilador genera una especialización de la misma. Array<int,4> → T equivalente a int y N equivalente a 4.

```cpp
#include <iostream>
#include "array.hpp" // fichero de cabecera conteniendo Array<T,N>

int main()
{
    Array<int,4> m1; // array de cuatro ints

    for (int i = 0; i < m1.size(); ++i)
        m1.at(i) = i + 1;

    std::cout << "Front: " << m1.front() << " Back: "
              << m1.back(); // output: Front: 1 Back: 4

    Array<double,7> m2; // array de siete doubles
    m2.at(3) = 8.97;
    m2.at(4) = 1.03;

    std::cout << m2.at(3) + m2.at(4); // output: 10
}
```

# 6. Resumen

La creación de clases y funciones parametrizadas en C++ es la base de la programación genérica. Esto es una herramienta fundamental en el diseño e implementación:

- **Estructuras de datos:** Es posible elegir en tiempo de compilación el tipo de datos a almacenar en la estructura. El compilador es el encargado de generar su versión correspondiente a través de la plantilla de clase.
- **Algoritmos genéricos:** capaces de realizar su operación de búsqueda u ordenación sin necesidad de conocer la estructura específica con la que operan.