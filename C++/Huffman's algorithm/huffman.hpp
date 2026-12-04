#pragma once
#include <list>
#include <map>
#include <string>
#include <queue>
#include <stack>
#include <memory>
using namespace std;
using char_store = list<pair<char32_t, uint64_t>>;

// Алгоритм Хаффмана - алгоритм оптимального префиксного кодирования алфавита.
// Префиксный - ни один код не является началом (префиксом) другого
// Сложность - O(NlogN)

class huffman
{
    struct node
    {
        uint64_t freq = 0;
        char32_t ch = 0;
        shared_ptr<node> l = nullptr;
        shared_ptr<node> r = nullptr;
        node() = default;
        node(uint64_t f, char32_t c, node l, node r) : freq(f), ch(c), l(make_shared<node>(l)), r(make_shared<node>(r)) {}
        node(uint64_t f, char32_t c) : freq(f), ch(c) {}
    };
    struct NodeComparator
    {
        bool operator()(const node &left, const node &right) const
        {
            if (left.freq != right.freq)
                return left.freq > right.freq;
            return left.ch > right.ch;
        }
    };

    char_store chars;                                        // Отсортированный по убыванию список символов и их кол-во
    priority_queue<node, vector<node>, NodeComparator> tree; // Дерево Хаффмана
    node head_tree;
    map<char32_t, vector<bool>> codes; // Коды Хаффмана

    static bool sort_chars(const char_store::value_type &a,
                           const char_store::value_type &b)
    {
        if (a.second != b.second)
            return a.second < b.second; // Частота по убыванию

        return a.first < b.first; // При равенстве — символ по возрастанию
    }

    void collectCodes(vector<bool> &l, vector<bool> &r, const shared_ptr<node> n);
public:
    // Подсчитать символы в строке
    void setString(string);

    // Построить дерево Хаффмана
    void make_tree();

    // Извлечь коды
    void getCodes();
    map<char32_t, vector<bool>> Codes() const;
};