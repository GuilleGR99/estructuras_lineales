# 1. Clases y modificadores de acceso

El concepto central de la programación orientada a objetos es la clase, que actúa como unidad básica de encapsulamiento. Una clase es un prototipo que define los atributos y las operaciones que pueden realizarse sobre sus instancias.

Los modificadores de acceso `public` y `private` determinan el nivel de protección de los miembros de una clase. Las funciones miembro públicas forman parte de su interfaz pública y definen las operaciones que el usuario puede realizar sobre sus objetos.

Por el contrario, los miembros privados, ya sean atributos o funciones, solo pueden utilizarse desde el interior de la clase y desde sus funciones o clases amigas.

```cpp
class Complex {
private:
    double re_, // parte real
           im_; // parte imaginaria

public:
    // constructor no explícito:
    Complex(double const& re = 0.0, double const& im = 0.0)
        : re_{re}, im_{im} { }

    // resto de la interfaz pública (aún por definir)
};
```

> [!note]
> Es una buena práctica terminar los nombres de los atributos privados de una clase con un guion bajo, para distinguirlos de otras variables locales.

# 2. Constructor de la clase

El constructor crea una instancia de tipo `Complex` e inicializa sus atributos privados `re_` e `im_`, ambos de tipo `double`. La inicialización se realiza mediante la lista `re_{re}, im_{im}`. Como no es necesario realizar ninguna operación adicional, el cuerpo del constructor está vacío.

# 3. Interfaz pública

Los atributos privados definen la estructura interna de una clase. El acceso a ellos se controla mediante la interfaz pública, que puede incluir métodos para consultar y modificar sus valores.

```cpp
#include <cmath>

class Complex {
    double re_, im_;

public:
    Complex(double const& re = 0.0, double const& im = 0.0)
        : re_{re}, im_{im} { }

    // acceso:
    double const& real() const { return re_; }
    double& real() { return re_; }
    double const& imag() const { return im_; }
    double& imag() { return im_; }

    // norma al cuadrado, argumento y complejo conjugado:
    double norm() const { return re_*re_ + im_*im_; }
    double arg() const { return std::atan2(im_, re_); }
    Complex conj() const { return {re_, -im_}; }
};
```

# 4. Especificador `const`

Los métodos declarados con el especificador `const` no pueden modificar el objeto sobre el que se invocan. En particular, no pueden modificar sus atributos no estáticos ni llamar a otros métodos que no sean constantes.

En el ejemplo, los métodos `real()` e `imag()` están sobrecargados: existen una versión constante y otra no constante.

- **Versiones constantes:** pueden invocarse sobre objetos constantes y no constantes. Devuelven referencias constantes, por lo que permiten consultar los valores, pero no modificarlos.
- **Versiones no constantes:** solo pueden invocarse sobre objetos no constantes. Devuelven referencias no constantes, por lo que permiten consultar y modificar los valores.

Los demás métodos constantes, como `norm()`, `arg()` y `conj()`, pueden invocarse tanto sobre objetos constantes como no constantes.

# 5. Clases genéricas

La clase anterior utiliza `double` como tipo de dato para representar las partes real e imaginaria. Una solución más flexible consiste en definirla como una plantilla de clase, de modo que el usuario pueda elegir el tipo de dato: `float`, `double` o `long double`.

```cpp
#include <cmath>
#include <type_traits>

template<typename T> // el parámetro de la plantilla debe ser un tipo T válido
class Complex {
    // restringimos T a tipo coma flotante:
    static_assert(std::is_floating_point<T>::value,
                  "Value type must be float, double, or long double");

    T re_, im_;

public:
    Complex(T const& re = T{}, T const& im = T{})
        : re_{re}, im_{im} { }

    // acceso:
    T const& real() const { return re_; }
    T& real() { return re_; }
    T const& imag() const { return im_; }
    T& imag() { return im_; }

    // norma al cuadrado, argumento y complejo conjugado:
    T norm() const { return re_*re_ + im_*im_; }
    T arg() const { return std::atan2(im_, re_); }
    Complex conj() const { return {re_, -im_}; }
};
```

# 6. Sobrecarga de operadores

La sobrecarga de operadores permite definir cómo se comportan los operadores habituales cuando se utilizan con objetos de una clase. En este caso, se implementan los operadores de asignación compuesta `+=`, `-=` y `*=` para operar con otros números complejos o con escalares del tipo `T`.

```cpp
template<typename T>
class Complex {
    // ...
public:
    // ...
    Complex& operator+=(Complex const& z)
    {
        re_ += z.re_;
        im_ += z.im_;
        return *this;
    }

    Complex& operator+=(T const& t)
    {
        re_ += t; // im_ permanece sin modificar
        return *this;
    }

    Complex& operator-=(Complex const& z)
    {
        re_ -= z.re_;
        im_ -= z.im_;
        return *this;
    }

    Complex& operator-=(T const& t)
    {
        re_ -= t;
        return *this;
    }

    Complex& operator*=(Complex const& z)
    {
        T const r = re_*z.re_ - im_*z.im_;
        im_ = re_*z.im_ + im_*z.re_;
        re_ = r;
        return *this;
    }

    Complex& operator*=(T const& t)
    {
        re_ *= t;
        im_ *= t;
        return *this;
    }
};
```

Estos operadores devuelven una referencia al propio objeto modificado. De este modo, se pueden encadenar operaciones y se mantiene la asociatividad de izquierda a derecha. Por ejemplo, `a += b += c` equivale a `a += (b += c)`.

La siguiente implementación define el operador `+` como una función externa a la clase. Así se permiten operaciones entre dos números complejos y entre números complejos y escalares, independientemente de cuál sea el operando izquierdo.

```cpp
template<typename T> class Complex { /* previous code */ };

template<typename T> inline
Complex<T> operator+(Complex<T> const& x, Complex<T> const& y)
noexcept
{
    auto r = x;
    r += y;
    return r;
}

template<typename T> inline
Complex<T> operator+(Complex<T> const& x, T const& y) noexcept
{
    auto r = x;
    r += y;
    return r;
}

template<typename T> inline
Complex<T> operator+(T const& x, Complex<T> const& y) noexcept
{
    auto r = y;
    r += x;
    return r;
}

// etc.
```
