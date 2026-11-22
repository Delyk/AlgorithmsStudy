#include "graph_algorhythms.hpp"
#include "graph.hpp"
#include <queue>
#include <stack>
#include <unordered_set>
using namespace graph;

bool bfs(basic_graph<int> &g, int target)
{
    std::unordered_set<int> visited; // Список посещённых узлов
    std::queue<int> orders;          // Очередь узлов
    int start = g.mostCoherent();    // Начинаем с самого связного узла
    visited.insert(start);
    orders.push(start);
    while (!orders.empty()) // Пока очередь не пуста
    {
        int node = orders.front(); // Извлечь элемент из очереди
        orders.pop();
        if (node == target)
        {
            return true;
        }
        visited.insert(node); // Пометить ноду посещённой
        for (auto &n : g.neighbours(node))
        { // Проходим по каждым преемникам узла
            if (!visited.count(n))
            {                      // Если узел не посещён
                orders.push(n);    // В очередь
                visited.insert(n); // Пометить как посещённый
            }
        }
    }
    return false;
}

static bool recursive_bfs_helper(basic_graph<int> &g, std::queue<int> &q, std::unordered_set<int> &visited, int &target)
{
    if (q.empty())
    {
        return false; // Если очередь пуста - не нашли
    }
    int node = q.front(); // Извлекаем следующий элемент
    q.pop();
    for (auto &v : g.neighbours(node))
    { // Проходим по соседям элемента
        if (v == target)
        { // Если искомая нода это наша цель, то возвращаемся
            return true;
        }
        if (!visited.count(v))
        {                      // Если элемент не посещался
            visited.insert(v); // Отмечаем его как посещённый
            q.push(v);         // Добавляем в очередь
        }
    }
    return recursive_bfs_helper(g, q, visited, target);
}

bool recursive_bfs(basic_graph<int> &g, int target)
{
    std::unordered_set<int> visited;
    std::queue<int> q;
    int start = g.mostCoherent(); // Начинаем с наиболее связного элемента
    if (target == start)
    {
        return true;
    }
    visited.insert(start);
    q.push(start);

    return recursive_bfs_helper(g, q, visited, target);
}

bool dfs(basic_graph<int> &g, int target)
{
    std::unordered_set<int> visited;
    std::stack<int> st;
    int start = g.mostCoherent(); // Начинаем с самого свзяного элемента

    st.push(start);

    while (!st.empty()) // Пока стек не пустой
    {
        int u = st.top(); // Берём верхний элемент
        if (u == target)
        {
            return true;
        }
        st.pop();
        if (visited.count(u))
        { // Если вершина уже посещена - следующая итерация
            continue;
        }

        visited.insert(u);

        // Добавляем соседей, но в обратном порядке
        // Поскольку в стеке - последний пришёл - первый ушёл
        // Нужно, чтобы первый сосед был обработан первым
        std::vector<int> n = g.neighbours(u);
        for (auto it = n.rbegin(); it != n.rend(); it++)
        {

            if (!visited.count(*it))
            {                 // Если вершина не посещена
                st.push(*it); // Добавляем в стек
            }
        }
    }
    return false;
}

static bool recursive_dfs_helper(basic_graph<int> &g, std::unordered_set<int> visited, int v, int target)
{
    if (v == target) // Если искомая вершина найдена - заканчиваем
    {
        return true;
    }
    visited.insert(v);
    for (int c : g.neighbours(v)) // Проверяем всех соседей вершины
    {
        if (!visited.count(c)) // Если она ещё не посещена
        {
            if (recursive_dfs_helper(g, visited, c, target))
                return true; // Посещаем
        }
    }
    return false;
}

bool recursive_dfs(basic_graph<int> &g, int target)
{
    int start = g.mostCoherent(); // Начинаем со самого связного узла
    std::unordered_set<int> visited;

    return recursive_dfs_helper(g, visited, start, target);
}