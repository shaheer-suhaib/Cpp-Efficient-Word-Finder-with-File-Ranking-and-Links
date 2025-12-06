#include "TST.h"

TST::TST() : root(nullptr) {}

bool TST::r_insert(const std::string& s, Node*& r, int id) {
    if (s.length() == 0) return true;

    if (r == nullptr) {
        r = new Node(s[0]);
    }

    if (s[0] < r->chr) {
        return r_insert(s, r->left, id);
    }
    else if (s[0] > r->chr) {
        return r_insert(s, r->right, id);
    }
    else {
        if (s.length() == 1) {
            r->is_end = true;
            r->docWrd_freq[id]++;
            return true;
        }
        else {
            return r_insert(s.substr(1), r->mid, id);
        }
    }
}

Node* TST::r_search(const std::string& s, Node* r) {
    if (r == nullptr) return nullptr;

    if (s[0] < r->chr) {
        return r_search(s, r->left);
    }
    else if (s[0] > r->chr) {
        return r_search(s, r->right);
    }
    else {
        if (s.length() == 1) {
            return r->is_end ? r : nullptr;
        }
        return r_search(s.substr(1), r->mid);
    }
}

void TST::collectSuggestions(Node* node, const std::string& prefix, std::vector<std::string>& suggestions) {
    if (node == nullptr) return;

    if (node->is_end) {
        suggestions.push_back(prefix + node->chr);
    }

    collectSuggestions(node->left, prefix, suggestions);
    collectSuggestions(node->mid, prefix + node->chr, suggestions);
    collectSuggestions(node->right, prefix, suggestions);
}

Node* TST::getNodeForPrefix(const std::string& prefix, Node* r) {
    if (r == nullptr || prefix.empty()) return r;

    if (prefix[0] < r->chr) {
        return getNodeForPrefix(prefix, r->left);
    } else if (prefix[0] > r->chr) {
        return getNodeForPrefix(prefix, r->right);
    } else {
        if (prefix.length() == 1) {
            return r;
        } else {
            return getNodeForPrefix(prefix.substr(1), r->mid);
        }
    }
}

std::vector<std::pair<int, int>> TST::sort_by_frequency(std::unordered_map<int, int>& freq_map) {
    std::priority_queue<std::pair<int, int>> pq;
    for (auto& entry : freq_map) {
        pq.push({ entry.second, entry.first });
    }

    std::vector<std::pair<int, int>> sorted_freq;
    while (!pq.empty()) {
        sorted_freq.push_back(pq.top());
        pq.pop();
    }

    return sorted_freq;
}

void TST::insert(const std::string& s, int id) {
    if (s.empty()) return;
    r_insert(s, root, id);
}

#include <sstream>  // For std::istringstream

std::vector<std::pair<int, int>> TST::search(const std::string& query) {
    std::istringstream ss(query);
    std::string term;
    std::vector<std::string> terms;
    std::vector<std::unordered_map<int, int>> term_frequencies;
    std::unordered_map<int, int> combined_freq;
    bool is_and = false, is_or = false;

    while (ss >> term) {
        if (term == "AND") {
            is_and = true;
        } else if (term == "OR") {
            is_or = true;
        } else {
            terms.push_back(term);
            Node* node = r_search(term, root);
            if (node) {
                term_frequencies.push_back(node->docWrd_freq);
            } else {
                term_frequencies.push_back({});
            }
        }
    }

    if (is_and) {
        // AND logic: Intersection of document IDs
        if (!terms.empty()) {
            combined_freq = term_frequencies[0];
            for (size_t i = 1; i < term_frequencies.size(); ++i) {
                std::unordered_map<int, int> temp_freq;
                for (const auto& entry : term_frequencies[i]) {
                    if (combined_freq.count(entry.first)) {
                        temp_freq[entry.first] = combined_freq[entry.first] + entry.second;
                    }
                }
                combined_freq = std::move(temp_freq);
            }
        }
    } else if (is_or) {
        // OR logic: Union of document IDs
        for (const auto& freq_map : term_frequencies) {
            for (const auto& entry : freq_map) {
                combined_freq[entry.first] += entry.second;
            }
        }
    } else {
        // Single term search
        if (!term_frequencies.empty()) {
            combined_freq = term_frequencies[0];
        }
    }

    std::vector<std::pair<int, int>> sorted_combined_freq = sort_by_frequency(combined_freq);
    return sorted_combined_freq;
}

std::vector<std::string> TST::getSuggestions(const std::string& prefix) {
    std::vector<std::string> suggestions;
    Node* node = getNodeForPrefix(prefix, root);

    if (node == nullptr) return suggestions;

    if (node->is_end) {
        suggestions.push_back(prefix);
    }

    collectSuggestions(node->mid, prefix, suggestions);
    return suggestions;
}
