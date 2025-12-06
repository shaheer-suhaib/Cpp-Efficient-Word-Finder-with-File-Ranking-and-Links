#ifndef NODE_H
#define NODE_H

#include <unordered_map>
#include <string>

struct Node {
    char chr;
    std::unordered_map<int, int> docWrd_freq;
    Node* left;
    Node* mid;
    Node* right;
    bool is_end;

    Node(char c) : chr(c), left(nullptr), mid(nullptr), right(nullptr), is_end(false) {}
};

#endif // NODE_H
