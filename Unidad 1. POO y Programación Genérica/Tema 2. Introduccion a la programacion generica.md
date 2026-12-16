# 1. TAD genérico

Los **TAD genéricos** son tipos abstractos de datos que permiten crear distintas especializaciones en función de los parámetros proporcionados por el usuario.

Una aplicación habitual es la implementación de contenedores. El TAD genérico `Lista<T>` representa una familia de listas que comparten las mismas operaciones, pero se diferencian en el tipo de datos `T` que contienen.

De esta forma, se puede proporcionar una especificación algebraica unificada para listas que almacenan datos de diferentes tipos.

En **C++** pueden crearse tipos abstractos de datos genéricos mediante plantillas de clase (*class templates*).

## 1.1. Ejemplo: TAD genérico Array<T,N>

`Array<T,N>` representa matrices unidimensionales de objetos de tipo `T` y longitud `N`.

    Array<T,N> TYPE
        SIGNATURE:
            PARAMETERS: T (data type), N (array's length)
            VALUES: Natural, Boolean
            OPERATIONS:
                init: → Array
                at: Array x Natural → T  // acceso al elemento especificado
                front: Array → T         // acceso al primer elemento
                back: Array → T          // acceso al último elemento
                size: Array → N          // longitud del array
                empty: Array → Boolean   // ¿está el array vacío?
        AXIOMS:
            VARIABLES:
                n ∈ Natural; a ∈ Array; t ∈ T
            EQUATIONS:
                at(a,n) = t, donde t es el elemento n-ésimo del array
                size(a) = N
                empty(a) = TRUE si y solo si N == 0
                front(a) = t, donde t es el elemento 0 del array
                back(a) = t, donde t es el elemento (N-1)-ésimo del array

# 2. Plantillas de clase en C++

El lenguaje **C++** permite introducir tipos genéricos mediante plantillas de clase.

El ejemplo anterior se implementaría de la siguiente forma:

    template<typename T, int N>
    class Array {
        T matrix_[N];

    public:
        Array() = default; // constructor por defecto

        // Acceso:
        T& at(int idx) { return matrix_[idx]; }
        T const& at(int idx) const { return matrix_[idx]; }
        T& front() { return matrix_[0]; }
        T const& front() const { return matrix_[0]; }
        T& back() { return matrix_[N-1]; }
        T const& back() const { return matrix_[N-1]; }

        // Capacidad:
        int size() const { return N; }
        bool empty() const { return (N == 0); }
    };

# 3. Plantillas de función

C++ permite también introducir **plantillas de función** (*function templates*).

Funcionan como familias parametrizadas de funciones sobrecargadas y son útiles para implementar algoritmos genéricos.

Por ejemplo, podemos considerar una función que obtiene el mayor de dos datos del mismo tipo:

    template <typename T>
    T const& max(const T& a, const T& b)
    {
        return (a < b) ? b : a;
    }

De esta forma, no es necesario implementar una sobrecarga de la función para cada tipo de dato. El compilador deduce la versión de la plantilla que debe utilizar en función de los argumentos proporcionados.

# 4. Ficheros de cabecera .hpp

Es posible declarar las funciones miembro de una plantilla de clase y definirlas fuera de ella.

Estas funciones son, a su vez, plantillas que utilizan la misma lista de parámetros que la clase.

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

# 5. Especializaciones de una plantilla de clase

Al utilizar una plantilla de clase con unos parámetros determinados, el compilador genera una **especialización** de dicha plantilla.

Por ejemplo:

`Array<int,4>` → `T` equivale a `int` y `N` equivale a `4`.

Ejemplo de utilización:

    #include <iostream>
    #include "array.hpp" // Fichero de cabecera que contiene Array<T,N>

    int main()
    {
        Array<int,4> m1; // Array de cuatro enteros

        for (int i = 0; i < m1.size(); ++i)
            m1.at(i) = i + 1;

        std::cout << "Front: " << m1.front() << " Back: "
                  << m1.back(); // Salida: Front: 1 Back: 4

        Array<double,7> m2; // Array de siete números decimales
        m2.at(3) = 8.97;
        m2.at(4) = 1.03;

        std::cout << m2.at(3) + m2.at(4); // Salida: 10
    }

# 6. Resumen

La creación de clases y funciones parametrizadas en C++ constituye la base de la **programación genérica**. Es una herramienta fundamental en el diseño y la implementación de:

- **Estructuras de datos:** permiten elegir en tiempo de compilación el tipo de datos que se almacenará en la estructura. El compilador genera la versión correspondiente mediante la plantilla de clase.
- **Algoritmos genéricos:** permiten realizar operaciones de búsqueda u ordenación sin necesidad de conocer el tipo concreto de datos con el que trabajan, siempre que este cumpla los requisitos del algoritmo.
