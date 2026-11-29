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

std::vector<Vertex> shortestPathBFS(const Graph& graph, Vertex start, Vertex goal) {
    if (start == goal) return {start};

    std::vector<bool> visited(graph.size(), false);
    std::vector<Vertex> parent(graph.size(), 0);
    std::queue<Vertex> frontier;

    visited[start] = true;
    frontier.push(start);

    while (!frontier.empty()) {
        Vertex current = frontier.front();
        frontier.pop();
        for (Vertex next : graph[current]) {
            if (visited[next]) continue;
            visited[next] = true;
            parent[next] = current;
            if (next == goal) {
                std::vector<Vertex> path;
                for (Vertex v = goal; v != start; v = parent[v]) path.push_back(v);
                path.push_back(start);
                std::reverse(path.begin(), path.end());
                return path;
            }
            frontier.push(next);
        }
    }
    return {};
}

namespace {
void dfsVisit(const Graph& graph, Vertex current, std::vector<bool>& visited,
              std::vector<Vertex>& order) {
    visited[current] = true;
    order.push_back(current);
    for (Vertex next : graph[current]) {
        if (!visited[next]) dfsVisit(graph, next, visited, order);
    }
}
}

std::vector<Vertex> depthFirstOrder(const Graph& graph, Vertex start) {
    std::vector<bool> visited(graph.size(), false);  // fresh state each call
    std::vector<Vertex> order;
    dfsVisit(graph, start, visited, order);
    return order;
}
