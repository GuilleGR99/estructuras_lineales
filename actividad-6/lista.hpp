#include <utility>


namespace detail
{

    struct NodeBase
    {
        NodeBase *prev; // Nodo anterior.
        NodeBase *next; // Nodo siguiente.

        void hook(NodeBase *p)
        {
            next = p;
            prev = p->prev;
            p->prev = p->prev->next = this;
        }
        void unhook() noexcept
        {
            prev->next = next;
            next->prev = prev;
            next = prev = this;
        }
        void swap(NodeBase &p) noexcept
        {
            if (next != this)
            {
                if (p.next != &p)
                {
                    std::swap(next, p.next);
                    std::swap(prev, p.prev);

                    next->prev = prev->next = this;
                    p.next->prev = p.prev->next = &p;
                }
                else
                {
                    p.next = next;
                    p.prev = prev;

                    p.next->prev = p.prev->next = &p;
                    next = prev = this;
                }
            }
            else if (p.next != &p)
            {
                next = p.next;
                prev = p.prev;

                next->prev = prev->next = this;
                p.next = p.prev = &p;
            }
        }
    };

}

template <typename T>
class List
{
    struct Node : detail::NodeBase
    {
        T dat; // Dato almacenado en el nodo.
        Node(T const &d) : dat(d) {}
    };

    detail::NodeBase dnb_; // Nodo centinela.

public:
    struct ListIterator
    {
        detail::NodeBase *node;

        explicit ListIterator(detail::NodeBase *node_ = nullptr)
            : node{node_}
        {
        }

        bool operator==(ListIterator const &rhs) const
        {
            return node == rhs.node;
        }

        bool operator!=(ListIterator const &rhs) const
        {
            return node != rhs.node;
        }

        T &operator*() const
        {
            return static_cast<Node *>(node)->dat;
        }

        T *operator->() const
        {
            return std::addressof(static_cast<Node *>(node)->dat);
        }

        ListIterator &operator++() // Prefijo.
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

        ListIterator &operator--() // Prefijo.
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
    struct ListConstIterator
    {
        detail::NodeBase const *node;

        explicit ListConstIterator(detail::NodeBase const *node_ = nullptr)
            : node{node_}
        {
        }

        bool operator==(ListConstIterator const &rhs) const
        {
            return node == rhs.node;
        }

        bool operator!=(ListConstIterator const &rhs) const
        {
            return node != rhs.node;
        }

        T const &operator*() const
        {
            return static_cast<Node const *>(node)->dat;
        }

        T const *operator->() const
        {
            return std::addressof(static_cast<Node const *>(node)->dat);
        }

        ListConstIterator &operator++()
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

        ListConstIterator &operator--()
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

    List() // Crea una lista vacía.
        : dnb_{&dnb_, &dnb_}
    {
    }

    List(List<T> const &other) // Constructor de copia.
        : List<T>{}
    {
        try
        {
            for (auto const &val : other)
                pushBack(val);
        }
        catch (...)
        {
            clear();
            throw;
        }
    }
    ~List()
    {
        clear();
    }

    List<T> &operator=(List<T> const &other) // Asignación de copia.
    {
        // Idioma copy-and-swap:
        List<T> tmp{other};
        dnb_.swap(tmp.dnb_);
        return *this;
    } // tmp, que contiene la lista original, se destruye automáticamente.

    void insert(ListIterator position, T const &val)
    {
        Node *p = new Node{val};
        p->hook(position.node);
    }

    ListIterator erase(ListIterator position)
    {
        ListIterator ret{position.node->next};

        position.node->unhook();
        delete static_cast<Node *>(position.node);

        return ret;
    }

    void pushBack(T const &val)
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
    void clear()
    {
        auto current = dnb_.next;

        while (current != &dnb_)
        {
            auto tmp = current;
            current = current->next;
            delete static_cast<Node *>(tmp);
        }

        dnb_.next = dnb_.prev = &dnb_;
    }
};