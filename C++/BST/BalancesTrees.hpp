// АВЛ-дерево, Splay-дерево, B-дерево, 2-3 дерево, Красно-белое дерево
#include <memory>
using namespace std;

// Самобалансирующиеся бинарное АВЛ-дерево
template <class T>
class ABL
{
    struct node
    {
        T k;
        int bf;
        shared_ptr<node> p;
        shared_ptr<node> l;
        shared_ptr<node> r;
        node(T k) : k(k), p(nullptr), l(nullptr), r(nullptr), bf(0) {}
    };

    shared_ptr<node> head;

    bool balance(shared_ptr<node>);
    shared_ptr<node> find(T);
    void fixH(shared_ptr<node> n);
    void rotateLeft(shared_ptr<node>);
    void rotateRight(shared_ptr<node>);

public:
    // Конструкторы
    ABL() : head(nullptr) {}
    ABL(initializer_list<T>);
    ABL(const ABL &);
    ABL(ABL &&) noexcept;

    ABL &operator=(const ABL &);
    ABL &operator=(ABL &&) noexcept;

    // Прямой итератор
    class iterator
    {
        friend class ABL;
        shared_ptr<node> n = nullptr;
        explicit iterator(node *n) : n(n) {}

    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = shared_ptr<T>;
        using reference = T &;

        iterator() = default;

        reference operator*() const { return n->k; }
        pointer operator->() const { return make_shared<T>(n->k); }
        iterator &operator++()
        {

            return *this;
        }
        iterator operator++(int)
        {
            auto t = *this;
            ++*this;
            return t;
        }

        friend bool operator==(const iterator &a, const iterator &b) { return a.n.k == b.n.k; }
        friend bool operator!=(const iterator &a, const iterator &b) { return !(a == b); }
    };

    class const_iterator
    {
        friend class List;
        const shared_ptr<node> n = nullptr;
        explicit const_iterator(const node *n) : n(make_shared<node>(n)) {}

    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = const shared_ptr<T>;
        using reference = const T &;

        const_iterator() = default;
        const_iterator(iterator it) : n(it.n) {} // iterator -> const_iterator

        reference operator*() const { return n->k; }
        pointer operator->() const { return make_shared<T>(n->k); }
        const_iterator &operator++()
        {

            return *this;
        }
        const_iterator operator++(int)
        {
            auto t = *this;
            ++*this;
            return t;
        }

        friend bool operator==(const const_iterator &a, const const_iterator &b) { return a.n.k == b.n.k; }
        friend bool operator!=(const const_iterator &a, const const_iterator &b) { return !(a == b); }
    };

    iterator begin() noexcept { return iterator(head); }
    iterator end() noexcept { return iterator(nullptr); }
    const_iterator begin() const noexcept { return const_iterator(head); }
    const_iterator end() const noexcept { return const_iterator(nullptr); }
    const_iterator cbegin() const noexcept { return begin(); }
    const_iterator cend() const noexcept { return end(); }

    // Методы дерева
    void add(T);
    void remove(T);
    bool find(T) const;
    void merge(ABL);
    ABL split();
    bool empty() const { return head == nullptr; };
};

//*** Методы АВЛ-дерева ***/

// Конструктор списка
template <class T>
ABL<T>::ABL(initializer_list<T> l)
{
    for (auto t : l)
    {
        add(t);
    }
}

// Найти ноду куда можно вставить ключ
template <class T>
shared_ptr<typename ABL<T>::node> ABL<T>::find(T k)
{
    if (!head)
        return head;
    shared_ptr<node> cur = head;

    while (cur->l || cur->r)
    {
        if (k == cur->k)
        {
            return nullptr;
        }
        if (k < cur->k)
        {
            if (cur->l)
            {
                cur = cur->l;
            }
            else
            {
                return cur;
            }
        }
        else if (k > cur->k)
        {
            if (cur->r)
            {
                cur = cur->r;
            }
            else
            {
                return cur;
            }
        }
    }
    return cur;
}

// Сбалансировать
template <class T>
bool ABL<T>::balance(shared_ptr<node> cur)
{
    if (cur->bf >= 2) // Если баланс нарушен, то делаем повороты
    {
        rotateLeft(cur);
        return true;
    }
    if (cur->bf <= -2)
    {
        rotateRight(cur);
        return true;
    }
    return false;
}

// Восстановить фактор баланса
template <class T>
void ABL<T>::fixH(shared_ptr<node> n)
{
    n->bf = 0;
}

// Повернуть влево
template <class T>
void ABL<T>::rotateRight(shared_ptr<node> n)
{
    shared_ptr<node> p = n->p;
    if (p == head)
    {
        head = n;
    }
    n->p = p->p; // Новый родитель это старый родитель родителя
    p->p = n;    // Старый родитель это текущая нода теперь
    p->l = n->r; // Левая нода старого родителя это бывшая правая нода нового родителя
    p->l->p = p; // Заменяем родителя левой ноды на нового
    n->r = p;    // Правая нода нового родителя это старый родитель
    fixH(n);
}

// Повернуть вправо
template <class T>
void ABL<T>::rotateLeft(shared_ptr<node> n)
{
    shared_ptr<node> p = n->p;
    if (p == head)
    {
        head = n;
    }
    n->p = p->p; // Новый родитель это старый родитель родителя
    p->p = n;    // Старый родитель это текущая нода теперь
    p->r = n->l; // Правая нода старого родителя это бывшая левая нода нового родителя
    p->r->p = p; // Заменяем родителя правой ноды на нового
    n->l = p;    // Левая нода нового родителя это старый родитель
    fixH(n);
}

// Добавить ноду
template <class T>
void ABL<T>::add(T k)
{
    shared_ptr<node> n = make_shared<node>(k);
    if (!head)
    {
        head = n;
        return;
    }

    shared_ptr<node> where = find(k); // Найти свободную ноду для добавления
    int add = 0;                      // Фактор балансировки
    if (!where)
        return;

    n->p = where;     // Добавляем родителя новой ноде
    if (k > where->k) // Добавляем новую ноду в дерево
    {
        where->r = n;
        add = 1;
    }
    else
    {
        where->l = n;
        add = -1;
    }

    shared_ptr<node> cur = where;
    while (cur->p)
    { // Пересчитываем балансы
        cur->bf += add;
        if (cur->bf == 0)
            // Если баланс сохранился - выходим
            break;

        if (balance(cur))
        {
            break;
        }

        if (cur->p->l == cur)
        { // Если мы пришли слева, то отнимаем
            add--;
        }
        else if (cur->p->r == cur)
        { // Если справа, то прибавляем
            add++;
        }
        cur = cur->p;
    }
}