#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
#include <unordered_map>
#include <list>
#include <string>
#include <algorithm>

class Graph {
public:
    // Add a vertex to the graph
    void addVertex(const std::string& vertex);

    // Add an edge to the graph
    void addEdge(const std::string& src, const std::string& dest);

    // Check if an edge exists from src to dest
    bool is_edge(const std::string& src, const std::string& dest) const;

    // Display the graph
    void display() const;

    // Get the adjacency list
    const std::unordered_map<std::string, std::list<std::string>>& getAdjList() const;
    std::vector<std::string> shortestPath(const std::string& start, const std::string& end);

private:
    // Adjacency list representation using an unordered map and list
    std::unordered_map<std::string, std::list<std::string>> adjList;
};

#endif // GRAPH_H
