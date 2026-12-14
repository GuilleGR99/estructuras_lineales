# 1. Clases y modificadores de acceso

El concepto central de la programación orientada a objetos es el de la clase, que actúa como unidad básica de encapsulamiento. Es un prototipo que modela los atributos y las operaciones que pueden realizarse sobre cualquier instancia de la misma.

Los modificadores de acceso `public` y `private` definen el grado de protección de sus miembros. Las funciones miembro públicas forman parte de la interfaz pública de la clase, esto es, las operaciones que un usuario puede realizar sobre una clase.

En contra, los miembros privados, atributos o funciones, solo pueden ser accedidos desde el interior de la clase y por sus funciones/clases amigas.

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
> Es buena práctica el finalizar los nombres de los atributos privados de una clase con un guión bajo, con el fin de distinguirlos de otras variables locales.

# 2. Constructor de la clase

Se crea una instancia de tipo `Complex` inicializando los atributos privados `re_` e `im_`, ambos de tipo `double`. La asignación se realiza a través de una lista de inicialización `re_{re}, im_{im}`. Como no hay operaciones de inicialización adicionales, el cuerpo del constructor está vacío.

# 3. Interfaz pública

Los atributos internos definen la estructura interna de una clase. El grado de acceso a los atributos internos se decide a través de la interfaz pública. Es posible la creación de métodos para el acceso y modificación de atributos privados.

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

Los métodos declarados constantes a través de `const` no pueden modificar los objetos para los que son invocados. No pueden alterar los atributos no estáticos de la clase ni llamar a otros métodos no constantes. En el ejemplo, los métodos `real()` e `imag()` están sobrecargados mediante el especificador `const`, por ello:

- **Versiones constantes:** pueden ser invocadas por objetos constantes.
- **Versiones no constantes:** pueden ser invocadas por objetos no constantes. En este caso, se devuelven referencias a objetos no constantes, permitiendo operaciones de lectura y sobrescritura.

Los métodos constantes pueden ser invocados por objetos constantes y no constantes.

## 5. Clases genéricas

La clase anterior está diseñada para que el tipo de dato de los parámetros sea `double`. Una aproximación más correcta es diseñar esta clase como una plantilla de clase en la que el tipo de dato de los parámetros depende del usuario: `float`, `double` o `long double`.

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

## 6. Sobrecarga de operadores

La sobrecarga de operadores permite las operaciones entre miembros de una misma clase.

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
        re_ += t; // im_ permanence sin modificar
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

El resultado de las operaciones devuelve una referencia al propio objeto asignado con el fin de garantizar la asociatividad de izquierda a derecha de los operadores.

La siguiente implementación permite las operaciones entre escalares e instancias de la clase `Complex`.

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