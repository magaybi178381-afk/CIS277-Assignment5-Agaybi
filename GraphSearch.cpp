#include "GraphSearch.h"

#include <algorithm>
#include <queue>

Graph buildGraph(std::size_t vertexCount, const std::vector<Edge>& edges) {
    Graph graph(vertexCount);
    for (const Edge& e : edges) {
        graph[e.first].push_back(e.second);
        graph[e.second].push_back(e.first);
    }
    for (auto& row : graph) { 
        std::sort(row.begin(), row.end());
        row.erase(std::unique(row.begin(), row.end()), row.end());
    }
    return graph;
}
