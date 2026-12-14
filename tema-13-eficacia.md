# 13. Eficacia

## 2. Propiedades de los algoritmos

La complejidad de un algoritmo es una medida teórica que indica el comportamiento
del algoritmo conforme crece el tamaño de datos de la entrada. Este orden de
complejidad resulta crucial a la hora de programar códigos eficientes

En este tema hemos presentado una breve introducción al análisis de algoritmos.
Llamamos complejidad o eficiencia de un algoritmo a la cantidad de recursos
informáticos que necesita el programa para ejecutarse, ya sean espaciales (memoria)
o temporales (sobre los que hemos centrado nuestra atención)

El estudio de la eficiencia del algoritmo permite medir el coste
de los algoritmos y poder escoger la solución óptima de acuerdo a nuestras necesidades

Un algoritmo debe cumplir:
1. Proporcionar de forma clara el número y tipo de datos de entrada, así como sus
rangos de valores permitidos.
2. Declarar sin ambigüedad el objetivo del algoritmo, así como el tipo de dato
retornado si lo hubiese.
3. Obviamente, el algoritmo debe requerir un número finito de pasos para finalizar
su ejecución, estando prohibido que entre en un bucle sin fin.

## 3. Eficiencia
La eficiencia, puede especificarse en base al tiempo necesario de
ejecución del algoritmo en función del número de datos con los que opera el algoritmo.
Denotaremos como T(n) al tiempo de ejecución de un algoritmo para un tamaño de
entrada n.

## 4. Peor caso, mejor caso y caso medio
videntemente, la naturaleza de la entrada resulta crucial en la determinación del
tiempo T(n). Debemos distinguir:
- Mejor caso, en el que se realiza el menor número de operaciones posible.
- Peor caso, en el que se realiza el mayor número de operaciones posible.
- Caso medio, en el que se calcula el tiempo medio de ejecución sobre todas las
posibles ejecuciones para un mismo tamaño de entrada n. 

## 6. Notación O-grande
Caso medio, en el que se calcula el tiempo medio de ejecución sobre todas las
posibles ejecuciones para un mismo tamaño de entrada n. 

## 7.Propiedades de la notación O-grande
Pueden deducirse las siguientes propiedades simples a raíz de la definición de notación
asintótica:
1. 𝑐 · 𝑂൫𝑓(𝑛)൯ = 𝑂(𝑓(𝑛)) para cualquier constante 𝑐.
2. 𝑂൫𝑓(𝑛)൯ + 𝑂(𝑔(𝑛)) = 𝑂(𝑓(𝑛) + 𝑔(𝑛)).
3. 𝑂൫𝑓(𝑛)൯ · 𝑂(𝑔(𝑛)) = 𝑂(𝑓(𝑛) · 𝑔(𝑛)).
De forma general, dada una función 𝒇(𝒏), podemos establecer su notación O-grande
sin más que convertir los coeficientes de sus diversos términos a uno y eliminar todos
los términos de la expresión excepto el dominante,
Los algoritmos con complejidad polinómica o menor se denominan tratables (o
algoritmos P), mientras que aquellos de complejidad superior se dicen intratables
(NP)
![alt text](image-10.png)

## 8. Ejemplo calculo de O
![alt text](image-11.png)