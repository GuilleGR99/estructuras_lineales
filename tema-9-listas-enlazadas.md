# Tema 9. Listas enlazadas

## 9.2. Listas enlazadas vs vectores

En contraste con un vector, donde los objetos ocupan posiciones adyacentes, los elementos contenidos es una lista enlazada (nodos) se encuentran desperdigados en memoria. Siendo necesario que cada nodo almacene la posicion del elemento inmediatamente positerior (lista enlazada simple) y opcionalmente del elemento inmeditamente anterior (lista doblemente enlazada).

La lista es un contenedor dinamico que permite lainserccion y eliminación de elementos, sea cual sea su posición, en tiempo constante. No es posible el acceso aleatorio a sus elementos no esta permitido pero es posible avanzar y/o retroceder a lo largo de la estructura nodo a nodo mediante iteradores bidireccionales.

![alt text](image-4.png)

## 3. El TAD lista
```
List<T> TYPE

SIGNATURE:

PARAMETERS: T (data type)

VALUES: Natural, Boolean, Iterator

OPERATIONS:

init: → List

begin: List → Iterator // iterador al primer

elemento

end: List → Iterator // iterador a un

hipotético elemento posterior al último

insert: List, Iterator, T → Void // inserción de

un valor de tipo T frente al

// elemento referenciado por

el iterador

erase: List, Iterator → Void // eliminación de un

elemento referenciado por un iterador

front: List → T& // referencia al primer elemento

back: List → T& // referencial al último

elemento

size: List → N // número de elementos

empty: List → Boolean // ¿está la matriz vacía?

AXIOMS:

VARIABLES:

N &ϵ Natural; a ϵ List; t ϵ T

EQUATIONS:

size(a) = N, longitud de la lista (número de elementos)

empty(a) = TRUE si y sólo si N == 0

front(a) = t, donde t es el elemento 0 de la

matriz

back(a) = t, donde t es el elemento (N-1)-ésimo de

la matriz
```
## 4. Nodo base

La estructura NodeBase contiene dos punteros, uno al nodo anterior (prev) y otro al nodo posterior (next). Las operaciones de insercción, eliminación e intercambio de nodos en la lista, solo involucran los punteros asi que quedan definidas en la estructura NodeBase.
```
namespace detail {

struct NodeBase {

NodeBase* prev, // nodo anterior

* next; // siguiente nodo

void hook(NodeBase* p); // sitúa el nodo actual frente a p

void unhook(); // aísla al nodo actual del resto

void swap(NodeBase& p); // intercambia este nodo con el

nodo p

};

}
```
## 5. Operaciones basicas

### 5.1. Hook

La operaciones de inserccion (hook) inserta el nodo this (nodo que la invoca) delante del nodo p (pasado como argumento)

![alt text](image-5.png)
```c++

void hook(NodeBase* p) // inserta el nodo actual frente a p

{

next = p;

prev = p->prev;

p->prev = p->prev->next = this;

}
```
### 5.2. Unhook

La operación de desligadura (unhook): aisla el nodo this (nodo que la invoca), de forma que sus campos prev y next apunten a si mismo. En su ausencia el nodo anterior y posterior se apuntan entre si.

![alt text](image-6.png)
```c++

void hook() noexcept // aísla al nodo actual del resto

{

prev->next = next;

next->prev = prev;

next = prev = this;

}
```
### 5.3. Swap

La operación swap intercambia dos nodos, distinguiendose tres casos:

- El nodo this es parte de la lista, igual que el nodo p.

- El nodo this es parte de una lista, mientras que p esta aislado.

- El nodo this esta aislado, mientras que p es parte de una lista.

![alt text](image-7.png)
```c++

void swap(NodeBase& p) noexcept // intercambia este nodo con p

{

if (next != this) { // si este nodo ya forma parte de una

lista...

if (p.next != &p) { // ...al igual que p

std::swap(next,p.next);

std::swap(prev,p.prev);

next->prev = prev->next = this;

p.next->prev = p.prev->next = &p;

}

else { // ...si p está aislado

p.next = next;

p.prev = prev;

p.next->prev = p.prev->next = &p;

next = prev = this;

}

}

else if (p.next != &p) { // este nodo está aislado, pero no

así p

next = p.next;

prev = p.prev;

next->prev = prev->next = this;

p.next = p.prev = &p;

}

}
```
## 5.8. Plantilla de clase List<>

Los nodos constarán de tres campos, punteros prev y next a los nodos inmediatamente anterior y posterior, y el área de datos de tipo genérico T.
```c++

template<typename T>

class List {

struct Node : detail::NodeBase { // herencia pública

T dat; // dato almacenado en el nodo

Node(T const& d) : dat(d) { };

};

detail::NodeBase dnb_; // nodo centinela

public:

struct ListIterator; // a definir posteriormente

struct ListConstIterator;

// resto de la interfaz pública…

};
```
Una lista contiene un subobjeto detail::NodeBase, de nombre dnb_ que actuará como nodo centinela, proporcionará un indicador natural para finalizar las iteraciones a lo largo de la

estructura. Enlazaremos la lista circularmente a través de dicho nodo centinela. De esta manera, será posible acceder al inicio o al fondo de la lista partiendo del nodo centinela con una sola operación de avance o retroceso, (dnb_.next en el primer caso y dnb_.prev en el segundo)

![alt text](image-8.png)

## 9. Interfaz publica - constructores

Si una lista está vacía, el nodo centinela se referenciará a sí mismo a través de sus punteros next y prev. El constructor por defecto creará una lista vacía de acuerdo a esta

condición.
```c++

List() // crea una lista vacía

: dnb_{&dnb_,&dnb_} { } // constructor por defecto

(invariante de la clase)

List(List<T> const& other) // constructor copia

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

List<T>& operator=(List<T> const& other) // operador de

asignación copia

{

// copy-and-swap:

List<T> tmp{other};

dnb_.swap(tmp.dnb_);

return *this;

} // tmp (que contiene la lista original) se destruye

automáticamente en este punto
```
El constructor por defecto, inicializa la estructura vacía, deja aislado al nodo centinela, de modo que sus campos prev y next apuntan asi mismo. 

El constructor copia crea primeramente una lista vacía llamando al constructor por defecto. A continuación, introduce en el fondo de la lista una copia de cada elemento en la lista other mediante llamadas sucesivas a pushBack(). De producirse una excepción, se borra el contenido acumulado hasta ese

momento en la lista con clear() y se relanza la excepción. 

Para que el bucle for basado en rango contenido en el constructor copia funcione, la lista debe tener begin() y end() y definir unos iteradores bidireccionales adecuados ListIterator y

ListConstIterator.

## 10. Iteradores bidireccionales

Los iteradores deben de permitir el acceso secuencial a los elementos sin exponer la estructura interna.

> El iterador permitirá avanzar o retroceder a través de la lista nodo a nodo.

> Un iterador bidireccional it debe proporcionar las operaciones

de acceso (it→), lectura (=**it) y escritura (**it=) en sentido ascendente (++)

y descendente (--). Debe ser, comparable con otros iteradores

de su misma clase (==,!=). 

El iterador bidireccional es una clase que imita el comportamiento de un puntero. En concreto:

**no-constante**: los iteradores deberán ser implementados para ello como

clases que sobrecarguen los operadores necesarios para su uso. Concretamente,

la definición de la clase ListIterator toma la forma siguiente:
```c++

struct ListIterator { // añádase a la sección pública de la

plantilla List<>

detail::NodeBase* node;

explicit ListIterator(detail::NodeBase* node_ = nullptr) :

node{node_} { }

bool operator==(ListIterator const& rhs) const { return node

\== rhs.node; }

bool operator!=(ListIterator const& rhs) const { return node

!= rhs.node; }

T& operator*() const

{

    return static_cast<Node*>(node)->dat; // safe downcasting

}

T* operator->() const

{

return std::address_of(static_cast<Node*>(node)->dat); //

idem

}

ListIterator& operator++() // prefix

{

node = node->next;

return *this;

}

ListIterator operator++(int) // postfix

{

auto tmp = *this;

node = node->next;

return tmp;

}

ListIterator& operator--() // prefix

{

node = node->prev;

return *this;

}

ListIterator operator--(int) // postfix

{

auto tmp = *this;

node = node->prev;

return tmp;

}

};
```
Caso constante: una definición similar a la de la estructura anterior puede introducirse para los iteradores a objetos constantes ListConstIterator.
```c++

struct ListConstIterator {

detail::NodeBase const* node;

explicit ListConstIterator(detail::NodeBase const* node_ =

nullptr) : node{node_} { }

bool operator==(ListConstIterator const& rhs) const { return

node == rhs.node; }

bool operator!=(ListConstIterator const& rhs) const { return

node != rhs.node; }

T const& operator*() const

{

return static_cast<Node const*>(node)->data;

}

T const* operator->() const

{

return &(static_cast<Node const*>(node)->data);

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
## 11. Inserccion, eliminación e iteración

- insert(position,val): inserta una copia exacta de un elemento val dado frente al nodo referenciado por el iterador position.

- erase(position): elimina el nodo referenciado por el iterador position. La función devuelve un iterador al elemento posterior al eliminado (end() en caso de que este no existiese).

- pushBack(val): inserta una copia del elemento val al fondo de la lista.

- begin(): proporciona un iterador al primer nodo de la lista.

- end(): proporciona un iterador a un hipotético nodo posterior al último realmente contenido en la lista

las operaciones insert() y erase() poseen complejidad O(1), es decir, son de tiempo constante (su tiempo de ejecución es independiente del tamaño de la lista).
```cpp
void insert(ListIterator position, T const& val) // garantía

fuerte ante excepciones

{

Node* p = new Node{val};

p->hook(position.node); // inserta el nuevo nodo frente a

position

}

ListIterator erase(ListIterator position)

{

ListIterator ret{position.node->next};

position.node->unhook();

delete static_cast<Node*>(position.node);

return ret;

}

void pushBack(T const& val) { insert(ListIterator{&dnb_},val); }

ListConstIterator begin() const { return

ListConstIterator{dnb_.next}; }

ListIterator begin() { return

ListIterator{dnb_.next}; }

ListConstIterator end() const { return ListConstIterator{&dnb_};

}

ListIterator end() { return ListIterator{&dnb_}; }
```
Ejemplo muestra el modo de empleo de iteradores para borrar

el tercer elemento en una lista de enteros
```c++

List<int> list; // lista inicialmente vacía

// insertamos los enteros 1, 2, 3 y 4:

list.pushBack(1);

list.pushBack(2);

list.pushBack(3);

list.pushBack(4);

auto it = list.begin(); // iterador al primer elemento de la

lista

// hacemos avanzar el iterador nodo a nodo hasta alcanzar el

tercer elemento:

++it;

++it;

it = list.erase(it); // borramos el primer elemento

// imprimimos el nuevo tercer elemento:

std::out << *it << std::endl; // output: 4
```
## 12. Destructor

clear() borra el contenido actual de la lista, dejando al nodo centinela aislado.
```c++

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
El destructor es una llamada a esta función
```c++

\~List() { clear(); }
```
