# Tema 10. Pilas y colas

## 10.1. Métodos adicionales para la lista

La implementación de las pilas y las colas se basa en una lista.

Para ello, se añaden los siguientes métodos a la interfaz pública de la lista:

- `front()`: permite acceder al primer elemento de la lista.
- `back()`: permite acceder al último elemento de la lista.
- `pushFront()`: inserta un elemento al principio de la lista.
- `popFront()`: elimina el elemento situado al principio de la lista.

## 10.2. Esquema LIFO

Una pila es una estructura de datos que sigue el esquema LIFO (*Last In, First Out*). Es una colección en la que solo puede consultarse o eliminarse el último elemento insertado.

Su interfaz pública básica proporciona las siguientes operaciones:

- `top()`: permite acceder al elemento situado en la cima de la pila.
- `push()`: inserta un elemento en la cima.
- `pop()`: elimina el elemento situado en la cima.

![Esquema LIFO](image-9.png)

## 10.3. Plantilla `Stack<>`

La pila se implementa a partir de una lista, restringiendo el acceso a uno de sus extremos mediante su interfaz pública.

```cpp
template<typename T>
class Stack { // Estructura de datos LIFO.
    List<T> list_;

public:
    Stack() = default;

    // Acceso:
    T const& top() const { return list_.front(); }
    T& top() { return list_.front(); }

    // Modificadores:
    void push(T const& val) { list_.pushFront(val); }
    void pop() { list_.popFront(); }

    // Capacidad:
    bool empty() const { return list_.empty(); }
    std::size_t size() const { return list_.size(); }
};
```

La lista se almacena como dato miembro privado de la clase. La interfaz pública de `Stack<>` proporciona acceso únicamente a un conjunto restringido de las operaciones disponibles en la lista, permitiendo las operaciones propias de una pila.

## 10.4. Esquema FIFO

Una cola es una estructura de datos que sigue el esquema FIFO (*First In, First Out*). Es una colección en la que los elementos se insertan por un extremo y se extraen por el contrario.

Su interfaz pública básica proporciona las siguientes operaciones:

- `front()`: permite acceder al elemento situado al frente de la cola.
- `back()`: permite acceder al elemento situado al final de la cola.
- `push()`: inserta un elemento al final de la cola.
- `pop()`: elimina el elemento situado al frente de la cola.

## 10.5. Plantilla `Queue<>`

```cpp
template<typename T>
class Queue { // Estructura de datos FIFO.
    List<T> list_;

public:
    Queue() = default;

    // Acceso:
    T const& front() const { return list_.front(); }
    T& front() { return list_.front(); }

    T const& back() const { return list_.back(); }
    T& back() { return list_.back(); }

    // Modificadores:
    void pop() { list_.popFront(); }
    void push(T const& val) { list_.pushBack(val); }

    // Capacidad:
    bool empty() const { return list_.empty(); }
    std::size_t size() const { return list_.size(); }
};
```

La lista se almacena como dato miembro privado de la clase. Al igual que en `Stack<>`, la interfaz pública de `Queue<>` restringe las operaciones disponibles, proporcionando únicamente las propias de una cola.
