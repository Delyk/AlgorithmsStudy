#pragma once
#include <vector>
#include "graph.hpp"
using namespace graph;

//Поиск в ширину
bool bfs(basic_graph<int>&, int);

bool recursive_bfs(basic_graph<int>&, int);

//Поиск в глубину
bool dfs(basic_graph<int>&, int);

bool recursive_dfs(basic_graph<int>&, int);