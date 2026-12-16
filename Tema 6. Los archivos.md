# Tema 6. Los archivos

## 6.1. Los archivos

Un archivo es una unidad de almacenamiento que permite guardar información de forma permanente y organizada para facilitar su recuperación y procesamiento.

Los programas de ordenador normalmente trabajan con datos almacenados en la memoria principal. Trabajar con ella es muy eficiente en términos de tiempo de acceso, pero tiene el inconveniente de que es volátil y limitada. Por ello, los programas almacenan su información en dispositivos de almacenamiento secundario.

Estos dispositivos disponen de una gran capacidad de almacenamiento y son gestionados por el sistema operativo.

**Ventajas:**
- Permiten trabajar con un volumen mayor de datos.
- Los datos no se pierden al finalizar el programa.
- Los datos pueden compartirse entre distintas aplicaciones.

**Inconvenientes:**
- La manipulación de los datos es más compleja.
- Los accesos a los dispositivos de almacenamiento suelen ser bastante más lentos que los accesos a memoria principal.

Dependiendo de su contenido, podemos distinguir dos tipos de archivos:

- **Archivos de texto:** almacenan la información como una secuencia de caracteres, utilizando una codificación determinada, como ASCII o UTF-8.
- **Archivos binarios:** almacenan la información como una secuencia de bytes, sin interpretarla necesariamente como texto.

Dependiendo de su modo de acceso, podemos distinguir entre:

- **Archivos de acceso secuencial:** los datos se procesan siguiendo su orden de almacenamiento. Para llegar a un dato, normalmente es necesario recorrer los anteriores.
- **Archivos de acceso aleatorio:** permiten acceder a una posición concreta sin necesidad de recorrer previamente todo el contenido.

El modo de acceso no depende exclusivamente de que el archivo sea de texto o binario.

## 6.2. Trabajar con archivos

## 6.3. El manejo de archivos en C++

C++ permite trabajar con archivos mediante flujos de datos (*streams*). La biblioteca estándar proporciona las clases necesarias para realizar operaciones de lectura y escritura.

Se emplea la biblioteca `fstream`, que proporciona tres clases principales:

- `ifstream`: permite abrir archivos para lectura.
- `ofstream`: permite abrir archivos para escritura.
- `fstream`: permite abrir archivos tanto para lectura como para escritura.

Para declarar una variable de tipo flujo de datos:

```cpp
fstream idarchivo; // Declara un flujo para entrada y salida.
```

A continuación, se abre el archivo mediante el método `open`:

```cpp
idarchivo.open(nombredelarchivofisico, modo);
```

El parámetro `modo` determina cómo se abre el archivo. Algunos de los modos disponibles son:

- `ios::in`: apertura para lectura.
- `ios::out`: apertura para escritura.
- `ios::app`: añade los datos al final del archivo.
- `ios::binary`: apertura en modo binario.
- `ios::trunc`: elimina el contenido existente al abrir el archivo.

Es importante comprobar que el archivo se ha abierto correctamente antes de realizar operaciones sobre él.

Los flujos de archivos disponen de un método `close()` para cerrar explícitamente el archivo. Además, el destructor de las clases de flujo cierra automáticamente el archivo cuando el objeto abandona el ámbito en el que fue declarado.

## 6.4. Los archivos binarios

Dependiendo de cómo se interprete su contenido, podemos distinguir entre archivos de texto y archivos binarios.

- **Archivos de texto:** almacenan la información mediante caracteres codificados.
    - **Ventajas:**
        - Se pueden editar con editores de texto.
        - Facilitan el intercambio de información entre programas y plataformas.
        - Su contenido suele ser más fácil de inspeccionar.
    - **Inconvenientes:**
        - Pueden ocupar más espacio que una representación binaria equivalente.
        - Es necesario interpretar y convertir los datos durante su lectura y escritura.

- **Archivos binarios:** almacenan la información como una secuencia de bytes.
    - **Ventajas:**
        - Permiten almacenar datos en representaciones compactas.
        - Facilitan la lectura y escritura directa de bloques de bytes.
    - **Inconvenientes:**
        - Su contenido no suele ser legible directamente por una persona.
        - Es necesario conocer el formato utilizado para interpretar correctamente los datos.

Tanto los archivos de texto como los binarios pueden utilizarse mediante acceso secuencial o aleatorio, aunque las operaciones de posicionamiento pueden tener restricciones específicas en los archivos de texto.

## 6.5. Resumen

Un archivo es una secuencia de bytes que permite almacenar información de forma permanente para que los programas puedan recuperarla y procesarla.

En C++, se utilizan flujos de datos (*streams*) para trabajar con archivos. Se crean objetos de las clases `ifstream`, `ofstream` o `fstream` y, a continuación, se abren mediante el método `open`.

Antes de realizar operaciones de lectura o escritura, debe comprobarse que el archivo se ha abierto correctamente. Durante la lectura, se debe comprobar el estado del flujo para detectar errores o el final del archivo.

Una vez procesado el archivo, se puede cerrar explícitamente mediante el método `close()` o permitir que el destructor de la clase se encargue de cerrarlo automáticamente.
