# 1. Tipos abstractos de datos (TAD)

Un **tipo abstracto de dato (TAD)** es un modelo matemático formado por una colección de valores y un conjunto de operaciones que pueden realizarse sobre ellos.

# 2. Especificación algebraica

La **especificación algebraica** es la notación formal empleada para definir un TAD sin ambigüedades.

La especificación algebraica de un TAD contiene:

- **Signatura (sintaxis):** define los tipos de los parámetros de entrada y los tipos de salida de las operaciones.
- **Axiomas (semántica):** ecuaciones que especifican las relaciones y restricciones establecidas sobre el modelo.

## 2.1. Ejemplo 1: Booleano

Ejemplo de especificación de un TAD booleano:

    Boolean TYPE
        SIGNATURE:
            LITERALS: {TRUE, FALSE}
            OPERATIONS:
                init: Boolean → Boolean
                and: Boolean x Boolean → Boolean
                or: Boolean x Boolean → Boolean
                not: Boolean → Boolean
        AXIOMS:
            VARIABLE:
                p ∈ Boolean
            EQUATIONS:
                init(p) = p
                not(TRUE) = FALSE
                not(not(p)) = p
                p or not(p) = TRUE
                p or p = p
                p and not(p) = FALSE
                p and p = p

# 3. Ventajas del uso de TAD

- **Modularidad:** cada TAD puede implementarse en su propio módulo. Cada uno se encarga de un objetivo específico (alta cohesión) y es independiente del resto (bajo acoplamiento).
- **Abstracción:** el usuario de un TAD no necesita conocer su implementación interna para utilizarlo.
- **Flexibilidad:** la interfaz pública del TAD no se ve afectada por los cambios en su implementación.
- **Legibilidad:** mejora la legibilidad y la organización del código.

# 4. TAD en el lenguaje C++

Se necesitan mecanismos de encapsulación para que un lenguaje de programación permita desarrollar programas basados en TAD. **C++** permite hacerlo mediante el uso de clases.

Una **clase** es un tipo no primitivo, declarado por el usuario, que describe tanto los atributos como los métodos que pueden invocarse a través de los objetos de dicha clase.

# 5. Datos miembro privados e interfaz pública

Los modificadores de acceso `public` y `private` definen el nivel de protección de los miembros de una clase.

- **Miembros públicos (`public`):** definen la interfaz pública de la clase. Son accesibles desde cualquier punto de la aplicación a través de las instancias de la clase.
- **Miembros privados (`private`):** solo son accesibles desde las funciones miembro de la propia clase y desde otras entidades a las que se haya concedido acceso explícito.

> [!important] Concepto clave
>
> Los atributos de una clase que representa un tipo no-POD deben ser siempre privados. Hacerlos públicos se considera una mala práctica de diseño, ya que rompe el principio de encapsulación.

En **C++**, los miembros de una `class` son privados por defecto. En cambio, en una `struct`, todos los miembros son públicos por defecto.
