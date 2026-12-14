# Tema 6. Los archivos

## 6.2. Los archivos
Un archivo es un conjunto de información del mismo tipo tratado como una unidad de almacenamiento y organizado de forma estructurada para la
recuperación de un dato individual. 
Los programas de ordenador normalmente trabajan con datos almacenados en la memoria principal. Trabajar con la memoria principal es muy eficiente en tiempo de acceso, pero tiene el inconveniente de que es volátil y limitada. Por ello, almacenan su
información en dispositivos de almacenamiento.
Estos dispositivos disponen de una gran capacidad de almacenamiento y son gestionados directamente por
el sistema operativo.
Ventajas:
- Permite trabajar con un volumen mayor de datos.
- Los datos no se pierden al terminar el programa.
- Los datos pueden compartirse entre distintas aplicacione
Inconvenientes:
- La manipulación de los datos es más compleja.
- Los accesos a disco son bastante más lentos que los accesos a memoria.
Dependiendo de su contenido, podemos distinguir
dos tipos:
- Archivos de texto. Almacenan la información en modo texto; guardan los
caracteres ascii.
- Archivos binarios. La información se guarda en binario.
Dependiendo de su modo de acceso, los archivos se clasifican en:
- Archivos secuenciales: Los datos se almacenan de manera consecutiva, es decir, para acceder al
dato n antes hay que pasar por los n-1 datos anteriores. Los archivos de texto son de acceso secuencial.
- Archivos de acceso aleatorio: Se puede acceder a un dato concreto sin necesidad de pasar por todos los
anteriores.

## 6.3. Trabajar con archivos

## 6.4. El manejo de archivos en C++
C++ ve a un archivo como un stream. Todos los
archivos terminan con un marcador especial llamado fin de archivo.
Se emplea la libreria ```fstream```. Declarar una variable de tipo flujo de datos adecuada ```fstream idarchivo // declara un archivo para entrada y/o salida```. Abrir el flujo de datos ```idarchivo.open(nombredelarchivofisico, modo [,modo]);```
el destructor de la clase fstream se
encuentra diseñado de forma que la función close() sea invocada automáticamente
cuando el objeto abandona el ámbito donde fue declarado.

## 6.8. Los archivos binarios
Dependendiendo del contenido de los ficheros podemos diferencciar entre archivos de texto y archivos binarios.

- Archivos de texto: almacenan la info en caracteres ASCII. Su acceso es siempre secuencial.
    - Ventajas:
        - se pueeden editar con editores de texto
        - es mas facil compatir info entre programas
    - Inconvenientes:
        - su manipulación es mas complicada

- Archivos binarios: guardan información en binario. Puede ser de acceso secuencial o directo
    - Ventajas: 
        - su manejo es mas sencillo, ya que puede accederse a grupos de bytes mas complejos de una sola vez
    - Inconvenientes:
        - No se pueden editar desde fuera

## 6.9. Resumen

Un archivo es una secuencia de bits. Guardan la información con la que nuestro programa puede trabajar de manera permanente. 
La metodologia es la siguiente, se crean objetos fstream y a continuación se abren con el método open. Después de comprobar que el archivo se ha abierto correctamente, realizamos el proceso de
lectura, comprobando con cada lectura que no hemos alcanzado el final del archivo (eof) o escritura. Una vez procesado el archivo, lo cerraremos de forma explícita con el método close o permitiremos que el destructor de la clase se encargue.