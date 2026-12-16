# Tema 13. Eficacia

## 13.1. Propiedades de los algoritmos

La complejidad de un algoritmo es una medida teórica que describe cómo varía el consumo de recursos del algoritmo a medida que aumenta el tamaño de los datos de entrada. Este análisis resulta fundamental a la hora de desarrollar programas eficientes.

La complejidad o eficiencia de un algoritmo hace referencia a la cantidad de recursos informáticos que necesita para ejecutarse. Estos recursos pueden ser espaciales (memoria) o temporales (tiempo de ejecución). En este tema centraremos nuestra atención principalmente en la complejidad temporal.

El estudio de la eficiencia permite estimar el coste de los algoritmos y escoger la solución más adecuada según nuestras necesidades.

Un algoritmo debe cumplir las siguientes condiciones:

1. Proporcionar de forma clara el número y el tipo de datos de entrada, así como sus rangos de valores permitidos.
2. Declarar sin ambigüedad el objetivo del algoritmo y el tipo de dato retornado, si lo hubiese.
3. Requerir un número finito de pasos para finalizar su ejecución; no debe entrar en un bucle infinito.

## 13.2. Eficiencia

La eficiencia temporal puede especificarse en función del tiempo necesario para ejecutar un algoritmo según el tamaño de los datos de entrada.

Denotaremos como \(T(n)\) el tiempo de ejecución de un algoritmo para un tamaño de entrada \(n\).

## 13.3. Peor caso, mejor caso y caso medio

La naturaleza de los datos de entrada puede influir en el tiempo de ejecución \(T(n)\). Por ello, debemos distinguir:

- **Mejor caso:** situación en la que el algoritmo realiza el menor número de operaciones posible para un tamaño de entrada determinado.
- **Peor caso:** situación en la que realiza el mayor número de operaciones posible para un tamaño de entrada determinado.
- **Caso medio:** coste esperado del algoritmo, calculado considerando las posibles entradas de un mismo tamaño y una distribución de probabilidad sobre ellas.

## 13.4. Notación O-grande

La notación O-grande permite expresar una cota asintótica superior del crecimiento de una función, como el tiempo de ejecución \(T(n)\), cuando aumenta el tamaño de la entrada.

Se dice que \(f(n)\) pertenece a \(O(g(n))\) si existen constantes positivas \(c\) y \(n_0\) tales que:

\[
0 \leq f(n) \leq c \cdot g(n)
\qquad \text{para todo } n \geq n_0.
\]

Esta notación permite describir el crecimiento de una función ignorando los factores constantes y los términos de menor orden.

## 13.5. Propiedades de la notación O-grande

A partir de la definición de notación asintótica, pueden deducirse las siguientes propiedades:

1. \(c \cdot O(f(n)) = O(f(n))\), para cualquier constante positiva \(c\).
2. \(O(f(n)) + O(g(n)) = O(f(n) + g(n))\).
3. \(O(f(n)) \cdot O(g(n)) = O(f(n) \cdot g(n))\).

De forma general, para determinar la notación O-grande de una función polinómica, podemos ignorar los coeficientes constantes y los términos de menor orden, conservando el término dominante.

Por ejemplo:

\[
T(n) = 3n^2 + 5n + 7 \in O(n^2).
\]

Los problemas que pueden resolverse mediante algoritmos deterministas en tiempo polinómico pertenecen a la clase **P**. La clase **NP** contiene los problemas cuya solución puede verificarse en tiempo polinómico (equivalentemente, los problemas decidibles en tiempo polinómico por una máquina de Turing no determinista).

No debe confundirse pertenecer a NP con ser intratable: no se sabe si \(P = NP\), y no todos los problemas de NP son necesariamente intratables.

![Clases de complejidad](image-10.png)

## 13.6. Ejemplo de cálculo de O-grande

![Ejemplo de cálculo de O-grande](image-11.png)
