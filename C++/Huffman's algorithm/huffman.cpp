#include "huffman.hpp"
#include <algorithm>
#include <vector>
#include <string>
#include <memory>
#include <stack>

// Подсчёт символов в строке
void huffman::setString(string s)
{
    map<char32_t, uint64_t> char_count;
    for (auto ch : s)
    {
        char_count[ch]++;
    }
    chars = char_store(char_count.begin(), char_count.end());

    chars.sort(sort_chars);
}

// Построить дерево Хаффмана
void huffman::make_tree()
{
    for(const auto& [ch, fr] : chars) {
        tree.emplace(fr, ch);
    }

    while(tree.size() > 1) {
        node l = tree.top(); tree.pop();
        node r = tree.top(); tree.pop();
        tree.push(node{l.freq+r.freq, 0, l, r});
    }
    head_tree = tree.top();
    tree.pop();
}

void huffman::collectCodes(vector<bool> &l, vector<bool> &r, const shared_ptr<node> n) {
    if(n->ch) {
        codes[n->ch] = l;
        l.pop_back();
        r = l;
        return;
    }

    l.push_back(0);
    collectCodes(l, r, n->l);
    r.push_back(1); 
    collectCodes(r, l, n->r);
    if(!r.empty())
        r.pop_back();
    l = r;
}

//Получить коды Хаффмана из дерева
void huffman::getCodes() {
    vector<bool> l;
    vector<bool> r;
    collectCodes(l, r, make_shared<node>(head_tree));
}

map<char32_t, vector<bool>> huffman::Codes() const {
    return codes;
}