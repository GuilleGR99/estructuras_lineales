# 10. Pilas y colas

## 2. Metodos adicionales para la lista
La implementacion de pila y cola se basa en lista.
Se añaden los siguentes metodos a la lista:

- front(): da acceso al primer elemento de la lista
- back(): da acceso al ultimo elemento de la lista
- pushFront(): inserta un elemento en el frente de la lista.
- popFront(): elimina el elemento situado en el frente de la lista

## 3. Esquema LIFO
Una pila es una estructura de datos que sigue el esquema LIFO. Es una coleccion en la que solo puede consultarse/eliminarse el ultimo insertado.
La lista de funciones funciones miembro son:
- top(): acceder al elemento en la cima de la pila.
- push(): insertar un elemento en la cima
- pop(): eliminar el elemento en la cima

![alt text](image-9.png)

## 4. Plantilla Stack<>
La pila se implementa a partir de una lista restringiendo el acceso a un unico extremo de ella a traves de su interfaz publica.

´´´c++
template<typename T>
class Stack { // estructura de datos LIFO
List<T> list_;
public:
Stack() = default;
// acceso:
T const& top() const { return list_.front(); } // acceso a la
cima de la pila
T& top() { return list_.front(); }
// modificadores:
void push(T const& val) { list_.pushFront(val); } // insertar
elemento en la cima
void pop() { list_.popFront(); } // eliminar
elemento en la cima
// capacidad:
bool empty() const { return list_.empty(); }
std::size_t size() const { return list_.size(); }
};
´´´
a lista es almacenada como dato miembro privado de la clase. La interfaz pública de la clase da acceso
a un conjunto restringido de las operaciones permitidas por la lista, permitiendo
únicamente las operaciones esperadas para una pila

## 5. Esquema FIFO
Una cola sigue el esquema FIFO. Es una coleccion a la que se insertan elementos por un extremo y se extraen por el contrarion.
Su interfaz publica basica es:
- front(): acceder al elemento al frente de la cola
- back(): acceder al elemento en el fondo
- push(): insertar un elemento en el fondo
- pop(): eliminar el elemento en el frente

## 6. Plantilla Queue<>
´´´c++
template<typename T>
class Queue { // estructura de datos FIFO
List<T> list_;
public:
Queue() = default;
// acceso:
T const& front() const { return list_.front(); } // acceso al
frente de la cola
T& front() { return list_.front(); }
T const& back() const { return list_.back(); } // acceso al
fondo
T& back() { return list_.back(); }
// modificadores:
void pop() { list_.popFront(); } // eliminar
primer elemento
void push(T const& val) { list_.pushBack(val); } // añadir
al fondo
// capacidad:
bool empty() const { return list_.empty(); }
std::size_t size() const { return list_.size(); }
};
´´´