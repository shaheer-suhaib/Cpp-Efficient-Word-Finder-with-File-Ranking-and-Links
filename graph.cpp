#include "Graph.h"
#include <queue>

void Graph::addVertex(const std::string& vertex) {
    // Ensure the vertex is not already present
    if (adjList.find(vertex) == adjList.end()) {
        adjList[vertex] = std::list<std::string>();
    }
}

void Graph::addEdge(const std::string& src, const std::string& dest) {
    // Ensure both vertices exist in the graph
    if (adjList.find(src) == adjList.end()) {
        addVertex(src);
    }
    if (adjList.find(dest) == adjList.end()) {
        addVertex(dest);
    }
    // Add the edge from src to dest
    adjList[src].push_back(dest);
    // If the graph is undirected, add the reverse edge as well
    // adjList[dest].push_back(src);
}

bool Graph::is_edge(const std::string& src, const std::string& dest) const {
    auto it = adjList.find(src);
    if (it != adjList.end()) {
        // Find dest in the adjacency list of src
        const auto& neighbors = it->second;
        return std::find(neighbors.begin(), neighbors.end(), dest) != neighbors.end();
    }
    return false; // src not found
}

void Graph::display() const {
    for (const auto& pair : adjList) {
        std::cout << pair.first << ": ";
        for (const auto& vertex : pair.second) {
            std::cout << vertex << " ";
        }
        std::cout << std::endl;
    }
}

const std::unordered_map<std::string, std::list<std::string>>& Graph::getAdjList() const {
    return adjList;
}
std::vector<std::string> Graph::shortestPath(const std::string& start, const std::string& end) {
    std::unordered_map<std::string, std::string> prev;
    std::unordered_map<std::string, bool> visited;
    std::queue<std::string> q;

    q.push(start);
    visited[start] = true;

    while (!q.empty()) {
        std::string node = q.front();
        q.pop();

        if (node == end) {
            std::vector<std::string> path;
            for (std::string at = end; at != ""; at = prev[at]) {
                path.push_back(at);
            }
            std::reverse(path.begin(), path.end());
            return path;
        }

        for (const auto& neighbor : adjList[node]) {
            if (!visited[neighbor]) {
                q.push(neighbor);
                visited[neighbor] = true;
                prev[neighbor] = node;
            }
        }
    }

    return {}; // Return an empty path if there is no path from start to end
}
