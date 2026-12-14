# 1. Tipos abstractos de datos (TAD)

Un tipo abstracto de dato [[TAD]] es un modelo matematico formado por una colección de valores y el conjunto de operaciones que pueden realizarse sobre esta.

# 3. Especificación algebráica

La especificación algebraica es la notación formal empleada para definir sin ambiguedad un [[TAD]]. La especificación algebraica de un [[TAD]] contiene:

- Signatura (sintaxis): Tipos de parametros de entrada y tipos de salida de las operaciones.
- Axiomas (semantica): ecuaciones que especifican las relaciones y restricciones que se establecen sobre el modelo.

## 3.1 Ejemplo 1 - Booleano

Ejemplo de [[TAD]] booleano:

```text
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
```

# 4. Ventajas del uso de TAD

- Modularidad: Cada TAD puede implementarse en su modulo. Cada uno de ellos se encarga de un objetivo unico (alta cohesión) y es independiente del resto (bajo acoplamiento).
- Abstracción: El usuario de un [[TAD]] no necesita conocer su implementación interna para hacer uso del mismo.
- Flexibilidad: La interfaz publica del [[TAD]] no es afectada por cambios en su implementación.
- Legibilidad: Aumenta la legibilidad del código.

# 5. TAD en el lenguaje C++

Se necesitan de mecanismos de encapsulación para que un lenguaje de programación permita la programación basada en [[TAD]]. [[C++]] lo permite mediante el empleo de clases. Una clase es un tipo no-primitivo declarado por el usuario que describe tanto los atributos como los metodos invocables a traves de los objetos de dicha clase.

# 6. Datos miembro privados e interfaz publica

Los modificadores de acceso `public` y `private` definen el nivel de protección de los miembros de la clase.

- Los miembros publicos definen la interfaz publica de la clase. Son accesibles por las instancias de la clase desde cual punto de la aplicación.
- Los miembros privados son exclusivamente accesibles desde funciones miembro.

> [!important] Concepto clave
> Los atributos de una clase tipo no-POD deben de ser siempre privados, lo contrario se considera un mal diseño.

En [[C++]] los miembros de una clase son privados por defecto. En contraste con `struct` donde todos los miembros son publicos por defecto.