#ifndef TST_H
#define TST_H

#include <iostream>
#include <vector>
#include <unordered_map>
#include <string>
#include <queue>
#include "Node.h"

class TST {
private:
    Node* root;

    bool r_insert(const std::string& s, Node*& r, int id);
    Node* r_search(const std::string& s, Node* r);
    void collectSuggestions(Node* node, const std::string& prefix, std::vector<std::string>& suggestions);
    Node* getNodeForPrefix(const std::string& prefix, Node* r);
    std::vector<std::pair<int, int>> sort_by_frequency(std::unordered_map<int, int>& freq_map);

public:
    TST();
    void insert(const std::string& s, int id);
    std::vector<std::pair<int, int>> search(const std::string& s);
    std::vector<std::string> getSuggestions(const std::string& prefix);
};

#endif // TST_H
