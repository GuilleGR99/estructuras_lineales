# Tema 8. Clase `Vector`

En este tema analizaremos el funcionamiento del método principal del vector, denominado `pushBack()`, que introduce una copia de un elemento proporcionado como argumento al final del vector, incrementando su tamaño en una unidad.

## 8.1. Presentación

La estructura estándar `std::vector<>` se considera el contenedor dinámico por defecto del lenguaje C++. Representa una matriz unidimensional alojada en memoria dinámica, cuyo tamaño puede aumentar o disminuir durante la ejecución de un programa.

> Esta característica contrasta con la plantilla `Dynarray<>`, que no permite modificar el número de elementos de la matriz una vez establecido.

El hecho fundamental de que todos los elementos almacenados en el vector ocupen posiciones contiguas de memoria convierte a esta estructura en especialmente eficiente para determinados patrones de acceso.

## 8.2. Localidad

Podemos distinguir dos tipos de localidad:

- **Localidad espacial:** una vez que se referencia una determinada dirección de memoria, es muy probable que en breve se referencie otra dirección próxima.
- **Localidad temporal:** una vez que se referencia una determinada dirección de memoria, es muy probable que vuelva a referenciarse en el futuro.

Los ordenadores utilizan una jerarquía de memorias caché con el fin de reducir el tiempo de acceso a los datos almacenados en memoria.

![Jerarquía de memoria caché](image.png)

La caché de nivel \(k\) almacena copias de datos y/o instrucciones contenidas en el nivel inmediatamente inferior \(k+1\). En particular, la caché de nivel \(k\) tiene menor capacidad, pero ofrece un acceso más rápido que el nivel \(k+1\). A modo de ejemplo, la latencia de la memoria caché L1 puede ser de unos pocos ciclos, mientras que la de L2 suele ser mayor.

Los datos del nivel \(k+1\) se leen y se copian en el nivel inmediatamente superior \(k\) en bloques de tamaño fijo.

Así, cuando se requiere un objeto localizado en el nivel \(k+1\), primero se busca en el nivel superior \(k\). Si se encuentra en este nivel, la lectura puede realizarse directamente desde él (*cache hit*). En caso contrario (*cache miss*), el bloque que contiene al objeto en el nivel \(k+1\) debe copiarse en el nivel \(k\).

Cuanto mayor sea la localidad de una aplicación, más eficiente será el aprovechamiento de la jerarquía de memoria, al reducirse los accesos a niveles inferiores.

La clase estándar `std::vector<>` almacena sus elementos de manera secuencial, en direcciones contiguas de memoria. Por ello, suele ofrecer un buen comportamiento respecto a la localidad espacial y resulta *cache-friendly*.

En las siguientes imágenes se compara el uso de memoria al emplear un vector o una lista.

![Representación de un vector](image-1.png)

![Representación de una lista](image-2.png)

## 8.3. Estructura interna del vector

El vector contiene una serie de elementos almacenados en bloques contiguos de memoria, seguidos de un segmento adicional de memoria reservada en el que se pueden introducir nuevos elementos.

La implementación utiliza tres punteros:

- `v_` señala al primer elemento almacenado en el vector.
- `space_` señala a la primera posición libre que puede ocupar una llamada a `pushBack()`.
- `last_` señala a la posición posterior al espacio reservado para el vector, marcando el límite de su capacidad.

![Estructura interna del vector](image-3.png)

```cpp
template<typename T> // El tipo T debe poder construirse por defecto.
class Vector {
    T* v_,       // Inicio de la secuencia de elementos.
    * space_,    // Fin de la secuencia e inicio del espacio libre.
    * last_;     // Fin de la capacidad reservada para el vector.

public:
    Vector() // Genera un vector vacío.
        : v_{new T[0]}, space_{v_}, last_{v_}
    { }

    ~Vector() { delete[] v_; }

    // Resto de la interfaz pública...
};
```

## 8.4. Función `pushBack()`

`pushBack()`, cuya signatura es `void pushBack(T const& val)`, permite insertar elementos al final del vector.

- **Si el vector tiene una posición libre**, es decir, si los punteros `space_` y `last_` no apuntan a la misma dirección de memoria, se realiza una copia del argumento `val` en la posición indicada por `space_` y se incrementa dicho puntero en una unidad.

- **Si los punteros `space_` y `last_` coinciden**, debemos contemplar dos posibilidades:

    - **El vector está inicialmente vacío:** es la primera vez que realizamos una operación `pushBack()`. En tal caso, reservaremos espacio para dos elementos: el que se introduce mediante la operación actual y otro que podrá introducirse posteriormente.

    - **El vector contiene elementos, pero ha agotado su capacidad actual:** reservaremos un nuevo bloque de memoria dinámica cuya capacidad sea el doble de la capacidad anterior. A continuación, copiaremos el contenido de la matriz original en la nueva matriz. Una vez finalizada la copia y preparado el nuevo elemento, liberaremos la matriz original.

      Finalmente, reasignaremos convenientemente los punteros `v_`, `space_` y `last_` para que apunten a las posiciones correspondientes de la nueva matriz.

## 8.5. Implementación completa

```cpp
template<typename T>
class Vector {
    T* v_,
    * space_,
    * last_;

    void checkRange(std::size_t i) const
    {
        if (i >= size())
            throw std::out_of_range{"Out of range index"};
    }

public:
    // Definiciones de tipos:
    using value_type = T;
    using reference = T&;
    using const_reference = T const&;
    using iterator = T*;
    using const_iterator = T const*;
    using size_type = std::size_t;

    //-------------------------------------------------------------------
    // Construcción, copia y destrucción:

    Vector() // Crea un vector vacío.
        : v_{new T[0]}, space_{v_}, last_{v_}
    { }

    Vector(std::size_t size, value_type const& val)
        : v_{new T[size]},
          space_{v_ + size},
          last_{space_}
    {
        try {
            for (std::size_t i = 0; i < size; ++i)
                v_[i] = val;
        }
        catch (...) {
            delete[] v_;
            throw;
        }
    }

    Vector(Vector<T> const& other) // Constructor de copia.
        : v_{new T[other.size()]},
          space_{v_ + other.size()},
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

    Vector<T>& operator=(Vector<T> const& other)
    {
        // Operador de asignación de copia (copy-and-swap).
        Vector<T> tmp{other};

        std::swap(v_, tmp.v_);
        std::swap(space_, tmp.space_);
        std::swap(last_, tmp.last_);

        return *this;
    }
    // El vector original, almacenado ahora en tmp, se destruye
    // automáticamente al finalizar la función.

    ~Vector() { delete[] v_; }

    //-------------------------------------------------------------------
    // Modificadores:

    void pushBack(T const& val)
    {
        if (space_ == last_) {
            std::size_t sz = size(),
                        cp = (sz == 0) ? 2 : 2 * sz;

            T* newBlock = new T[cp];

            try {
                for (std::size_t i = 0; i < sz; ++i)
                    newBlock[i] = v_[i];

                newBlock[sz] = val;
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
        else {
            *space_ = val;
        }

        ++space_;
    }

    void popBack()
    {
        // Debe existir al menos un elemento.
        *(space_ - 1) = T{};
        --space_;
    }

    //-------------------------------------------------------------------
    // Capacidad:

    size_type size() const { return space_ - v_; }
    size_type capacity() const { return last_ - v_; }
    bool empty() const { return v_ == space_; }

    //-------------------------------------------------------------------
    // Acceso:

    reference operator[](size_type i) { return v_[i]; }
    const_reference operator[](size_type i) const { return v_[i]; }

    reference at(size_type i)
    {
        checkRange(i);
        return v_[i];
    }

    const_reference at(size_type i) const
    {
        checkRange(i);
        return v_[i];
    }

    iterator begin() { return v_; }
    const_iterator begin() const { return v_; }

    iterator end() { return space_; }
    const_iterator end() const { return space_; }
};
```
