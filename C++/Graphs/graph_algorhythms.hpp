#pragma once
#include <vector>
#include "graph.hpp"
using namespace graph;

//Поиск в ширину
std::vector<int> bfs(basic_graph<int>&, int);

std::vector<int> recursive_bfs(basic_graph<int>&, int);

//Поиск в глубину
std::vector<int> dfs(basic_graph<int>&, int);

std::vector<int> recursive_dfs(basic_graph<int>&, int);