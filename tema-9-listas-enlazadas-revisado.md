# Tema 9. Listas enlazadas

## 9.1. Listas enlazadas frente a vectores

A diferencia de un vector, cuyos elementos ocupan posiciones contiguas de memoria, los elementos de una lista enlazada se encuentran distribuidos por la memoria. Por ello, cada nodo almacena la dirección del nodo siguiente (en una lista simplemente enlazada) y, opcionalmente, la del nodo anterior (en una lista doblemente enlazada).

La lista es un contenedor dinámico que permite insertar y eliminar elementos en tiempo constante, siempre que se disponga de un iterador a la posición correspondiente. No permite el acceso aleatorio a sus elementos, pero sí avanzar o retroceder por la estructura, nodo a nodo, mediante iteradores bidireccionales.

![Comparación entre listas enlazadas y vectores](image-4.png)

## 9.2. El TAD lista

```text
List<T> TYPE

SIGNATURE:
PARAMETERS: T (data type)
VALUES: Natural, Boolean, Iterator

OPERATIONS:
init: → List
begin: List → Iterator // Iterador al primer elemento.
end: List → Iterator // Iterador a la posición posterior al último elemento.
insert: List, Iterator, T → Void // Inserta un valor delante del elemento referenciado.
erase: List, Iterator → Void // Elimina el elemento referenciado.
front: List → T& // Referencia al primer elemento.
back: List → T& // Referencia al último elemento.
size: List → N // Número de elementos.
empty: List → Boolean // Indica si la lista está vacía.

AXIOMS:
VARIABLES:
N ∈ Natural; a ∈ List; t ∈ T

EQUATIONS:
size(a) = N
empty(a) = TRUE si y solo si N == 0
front(a) = t, donde t es el primer elemento de la lista.
back(a) = t, donde t es el último elemento de la lista.
```

Las operaciones `front()` y `back()` requieren que la lista no esté vacía.

## 9.3. Nodo base

La estructura `NodeBase` contiene dos punteros: uno al nodo anterior (`prev`) y otro al nodo siguiente (`next`). Las operaciones de inserción, eliminación e intercambio de nodos solo necesitan manipular estos punteros. Por ello, se definen en `NodeBase`, sin depender del tipo de dato almacenado en cada nodo.

```cpp
namespace detail {

struct NodeBase {
    NodeBase* prev; // Nodo anterior.
    NodeBase* next; // Nodo siguiente.

    void hook(NodeBase* p); // Sitúa el nodo actual delante de p.
    void unhook();           // Aísla el nodo actual del resto.
    void swap(NodeBase& p);  // Intercambia este nodo con p.
};

}
```

## 9.4. Operaciones básicas

### 9.4.1. `hook`

La operación de inserción (`hook`) inserta el nodo actual (`this`) delante del nodo `p`, recibido como argumento.

![Operación hook](image-5.png)

```cpp
void hook(NodeBase* p)
{
    next = p;
    prev = p->prev;
    p->prev = p->prev->next = this;
}
```

### 9.4.2. `unhook`

La operación de desligadura (`unhook`) aísla el nodo actual (`this`). Para ello, hace que sus campos `prev` y `next` apunten al propio nodo. Mientras tanto, el nodo anterior y el posterior pasan a apuntarse entre sí.

![Operación unhook](image-6.png)

```cpp
void unhook() noexcept
{
    prev->next = next;
    next->prev = prev;
    next = prev = this;
}
```

### 9.4.3. `swap`

La operación `swap` intercambia la posición de dos nodos. Se distinguen tres casos:

- El nodo `this` forma parte de una lista, al igual que el nodo `p`.
- El nodo `this` forma parte de una lista, mientras que `p` está aislado.
- El nodo `this` está aislado, mientras que `p` forma parte de una lista.

![Operación swap](image-7.png)

```cpp
void swap(NodeBase& p) noexcept
{
    if (next != this) {
        if (p.next != &p) {
            std::swap(next, p.next);
            std::swap(prev, p.prev);

            next->prev = prev->next = this;
            p.next->prev = p.prev->next = &p;
        }
        else {
            p.next = next;
            p.prev = prev;

            p.next->prev = p.prev->next = &p;
            next = prev = this;
        }
    }
    else if (p.next != &p) {
        next = p.next;
        prev = p.prev;

        next->prev = prev->next = this;
        p.next = p.prev = &p;
    }
}
```

## 9.5. Plantilla de clase `List<>`

Los nodos constan de tres campos: los punteros `prev` y `next`, que apuntan a los nodos inmediatamente anterior y posterior, y el área de datos de tipo genérico `T`.

```cpp
template<typename T>
class List {
    struct Node : detail::NodeBase {
        T dat; // Dato almacenado en el nodo.
        Node(T const& d) : dat(d) { }
    };

    detail::NodeBase dnb_; // Nodo centinela.

public:
    struct ListIterator;
    struct ListConstIterator;

    // Resto de la interfaz pública...
};
```

Una lista contiene un subobjeto `detail::NodeBase`, denominado `dnb_`, que actúa como nodo centinela y proporciona un indicador natural para finalizar las iteraciones.

La lista se enlaza circularmente a través de dicho nodo centinela. De esta manera, es posible acceder al principio o al final de la lista partiendo del nodo centinela con una sola operación de avance o retroceso: `dnb_.next` en el primer caso y `dnb_.prev` en el segundo.

![Lista circular con nodo centinela](image-8.png)

## 9.6. Interfaz pública: constructores y asignación

Si una lista está vacía, el nodo centinela se referencia a sí mismo mediante sus punteros `next` y `prev`. El constructor por defecto crea una lista vacía que cumple esta condición.

```cpp
List() // Crea una lista vacía.
    : dnb_{&dnb_, &dnb_}
{ }

List(List<T> const& other) // Constructor de copia.
    : List<T>{}
{
    try {
        for (auto const& val : other)
            pushBack(val);
    }
    catch (...) {
        clear();
        throw;
    }
}

List<T>& operator=(List<T> const& other) // Asignación de copia.
{
    // Idioma copy-and-swap:
    List<T> tmp{other};
    dnb_.swap(tmp.dnb_);
    return *this;
} // tmp, que contiene la lista original, se destruye automáticamente.
```

El constructor por defecto inicializa la estructura vacía y deja aislado al nodo centinela, de modo que sus campos `prev` y `next` apuntan a sí mismo.

El constructor de copia crea primero una lista vacía mediante una llamada al constructor por defecto. A continuación, introduce al final de la lista una copia de cada elemento de `other`, mediante llamadas sucesivas a `pushBack()`.

Si se produce una excepción durante la copia, se elimina el contenido acumulado hasta ese momento mediante `clear()` y se vuelve a lanzar la excepción.

Para que el bucle `for` basado en rango del constructor de copia funcione, la lista debe proporcionar `begin()` y `end()`, así como los iteradores bidireccionales adecuados: `ListIterator` y `ListConstIterator`.

El operador de asignación utiliza el idioma *copy-and-swap*. Primero crea una copia temporal y después intercambia los nodos centinela de ambas listas. Al finalizar la función, la lista temporal contiene los elementos que pertenecían originalmente al objeto asignado y los libera mediante su destructor.

## 9.7. Iteradores bidireccionales

Los iteradores permiten acceder secuencialmente a los elementos sin exponer la estructura interna de la lista.

> El iterador permite avanzar o retroceder por la lista, nodo a nodo.

Un iterador bidireccional `it` debe proporcionar las siguientes operaciones:

- Acceso al elemento mediante `it->`.
- Lectura mediante `*it`.
- Escritura mediante `*it = valor`, si se trata de un iterador no constante.
- Avance mediante `++it` o `it++`.
- Retroceso mediante `--it` o `it--`.
- Comparación con otros iteradores de la misma categoría mediante `==` y `!=`.

El iterador bidireccional es una clase que imita el comportamiento de un puntero. El iterador no constante se puede definir de la siguiente manera:

```cpp
struct ListIterator {
    detail::NodeBase* node;

    explicit ListIterator(detail::NodeBase* node_ = nullptr)
        : node{node_}
    { }

    bool operator==(ListIterator const& rhs) const
    {
        return node == rhs.node;
    }

    bool operator!=(ListIterator const& rhs) const
    {
        return node != rhs.node;
    }

    T& operator*() const
    {
        return static_cast<Node*>(node)->dat;
    }

    T* operator->() const
    {
        return std::addressof(static_cast<Node*>(node)->dat);
    }

    ListIterator& operator++() // Prefijo.
    {
        node = node->next;
        return *this;
    }

    ListIterator operator++(int) // Postfijo.
    {
        auto tmp = *this;
        node = node->next;
        return tmp;
    }

    ListIterator& operator--() // Prefijo.
    {
        node = node->prev;
        return *this;
    }

    ListIterator operator--(int) // Postfijo.
    {
        auto tmp = *this;
        node = node->prev;
        return tmp;
    }
};
```

**Iterador constante**

Se puede introducir una definición similar para los iteradores a objetos constantes, denominada `ListConstIterator`.

```cpp
struct ListConstIterator {
    detail::NodeBase const* node;

    explicit ListConstIterator(detail::NodeBase const* node_ = nullptr)
        : node{node_}
    { }

    bool operator==(ListConstIterator const& rhs) const
    {
        return node == rhs.node;
    }

    bool operator!=(ListConstIterator const& rhs) const
    {
        return node != rhs.node;
    }

    T const& operator*() const
    {
        return static_cast<Node const*>(node)->dat;
    }

    T const* operator->() const
    {
        return std::addressof(static_cast<Node const*>(node)->dat);
    }

    ListConstIterator& operator++()
    {
        node = node->next;
        return *this;
    }

    ListConstIterator operator++(int)
    {
        auto tmp = *this;
        node = node->next;
        return tmp;
    }

    ListConstIterator& operator--()
    {
        node = node->prev;
        return *this;
    }

    ListConstIterator operator--(int)
    {
        auto tmp = *this;
        node = node->prev;
        return tmp;
    }
};
```

La diferencia principal es que `ListConstIterator` almacena un puntero a `NodeBase const` y devuelve referencias y punteros constantes a los datos. Por tanto, no permite modificar los elementos de la lista a través del iterador.

## 9.8. Inserción, eliminación e iteración

La interfaz pública proporciona las siguientes operaciones:

- `insert(position, val)`: inserta una copia del valor `val` delante del nodo referenciado por el iterador `position`.
- `erase(position)`: elimina el nodo referenciado por el iterador `position`. Devuelve un iterador al elemento siguiente al eliminado, que será `end()` si no existe dicho elemento.
- `pushBack(val)`: inserta una copia del valor `val` al final de la lista.
- `begin()`: proporciona un iterador al primer nodo de la lista.
- `end()`: proporciona un iterador al nodo centinela, que representa la posición posterior al último elemento.

Las operaciones `insert()` y `erase()` tienen complejidad O(1), siempre que ya se disponga de un iterador válido a la posición correspondiente. La búsqueda de esa posición puede requerir recorrer la lista y, por tanto, tener complejidad O(n).

```cpp
void insert(ListIterator position, T const& val)
{
    Node* p = new Node{val};
    p->hook(position.node);
}

ListIterator erase(ListIterator position)
{
    ListIterator ret{position.node->next};

    position.node->unhook();
    delete static_cast<Node*>(position.node);

    return ret;
}

void pushBack(T const& val)
{
    insert(ListIterator{&dnb_}, val);
}

ListConstIterator begin() const
{
    return ListConstIterator{dnb_.next};
}

ListIterator begin()
{
    return ListIterator{dnb_.next};
}

ListConstIterator end() const
{
    return ListConstIterator{&dnb_};
}

ListIterator end()
{
    return ListIterator{&dnb_};
}
```

La operación `insert()` ofrece la garantía fuerte ante excepciones: si la construcción del nuevo nodo falla, la lista permanece sin modificaciones.

**Ejemplo:** borrar el tercer elemento de una lista de enteros.

```cpp
List<int> list; // Lista inicialmente vacía.

// Insertamos los enteros 1, 2, 3 y 4.
list.pushBack(1);
list.pushBack(2);
list.pushBack(3);
list.pushBack(4);

auto it = list.begin(); // Iterador al primer elemento.

// Avanzamos hasta alcanzar el tercer elemento.
++it;
++it;

it = list.erase(it); // Borramos el tercer elemento.

// Mostramos el elemento que ocupa ahora esa posición.
std::cout << *it << std::endl; // Salida: 4.
```

## 9.9. Destructor

La función `clear()` elimina todos los nodos de la lista y deja aislado al nodo centinela.

```cpp
void clear()
{
    auto current = dnb_.next;

    while (current != &dnb_) {
        auto tmp = current;
        current = current->next;
        delete static_cast<Node*>(tmp);
    }

    dnb_.next = dnb_.prev = &dnb_;
}
```

El destructor de la clase se limita a invocar esta función:

```cpp
~List()
{
    clear();
}
```

De esta forma, al finalizar el tiempo de vida de un objeto `List`, se liberan automáticamente todos los nodos que contiene.
