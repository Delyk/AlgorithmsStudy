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
        explicit iterator(*n) : n(make_shared<node>(n)) {}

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

// Найти ноду куда можно вставить ключ
template <class T>
shared_ptr<ABL<T>::node> ABL<T>::find(T k)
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
        else
            (k > cur->k)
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
    return nullptr;
}

//Восстановить фактор баланса
template<class T>
void ABL<T>::fixH(shared_ptr<node> n) {
    int add = 0;
    if(n->l && n->r) {
        add = n->l->bf + n->r->bf;
    } else if(n->l) {
        add = n->l->bf;
    } else if(n->r) {
        add = n->r->bf;
    }
    n->bf+=add;
}

//Повернуть влево
template<class T>
void ABL<T>::rotateLeft(shared_ptr<node> n) {
    shared_ptr<node> p = n->p;
    n->p = n->r; //Родитель ноды это правый потомок
    n->r = n->p->l; //Правый потомок теперь это левый потомок правого потомка
    n->p->l = n; //Левый потомок бывшего правого потомка это бывший родитель
    n->p->p = p; //Родитель нового родителя это родитель старого родителя
    fixH(n);
}

//Повернуть вправо
template<class T>
void ABL<T>::rotateRight(shared_ptr<node> n) {
    shared_ptr<node> p = n->p;
    n->p = n->r; //Новый родитель это левый потомок
    n->l = n->p->r //Левый потомок это бывший правый потомок нового родителя
    n->p->r = n; //Правый потомок нового родителя это бывший родитель
    n->p->p = p; //Родитель нового родителя это бывший родитель старого родителя
    fixH(n);
}

// Добавить ноду
template <class T>
void ABL<T>::add(T k)
{
    shared_ptr<node> n(k);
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

        if (cur->bf >= 2) // Если баланс нарушен, то делаем повороты
        {
            rotateRight(cur);
            break;
        }
        if (cur->bf <= -2)
        {
            rotateLeft(cur);
            break;
        }

        if (cur->p->l == cur)
        { // Если мы пришли слева, то отнимаем
            add = -1;
        }
        else if (cur->p->r == cur)
        { // Если справа, то прибавляем
            add = 1;
        }
        cur = cur->p;
    }
}