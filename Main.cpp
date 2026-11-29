#include <iostream>
#include <string>
#include <vector>

#include "GraphSearch.h"

namespace {
char letter(Vertex v) { return static_cast<char>('A' + v); }

void printPath(const std::vector<Vertex>& path) {
    if (path.empty()) { std::cout << "Empty path"; return; }
    for (std::size_t i = 0; i < path.size(); ++i) {
        if (i) std::cout << " -> ";
        std::cout << letter(path[i]);
    }
    std::cout << " (" << path.size() - 1 << " walkways)";
}

void printOrder(const std::vector<Vertex>& order) {
    for (std::size_t i = 0; i < order.size(); ++i) {
        if (i) std::cout << ", ";
        std::cout << letter(order[i]);
    }
}

void runCase(const std::string& label, const std::vector<Edge>& edges,
             Vertex start, Vertex goal) {
    Graph g = buildGraph(6, edges);
    std::cout << label << "\n  BFS path: ";
    printPath(shortestPathBFS(g, start, goal));
    std::cout << "\n  DFS order: ";
    printOrder(depthFirstOrder(g, start));
    std::cout << "\n\n";
}
}

int main() {
    enum : Vertex { A, B, C, D, E, F };
    const std::vector<Edge> original = {{A, B}, {A, C}, {B, D}, {C, E}, {D, E}, {E, F}};
    const std::vector<Edge> noCE = {{A, B}, {A, C}, {B, D}, {D, E}, {E, F}};
    const std::vector<Edge> noEF = {{A, B}, {A, C}, {B, D}, {C, E}, {D, E}};

    runCase("Case 1: Original campus, A to F", original, A, F);
    runCase("Case 2: C-E closed, A to F", noCE, A, F);
    runCase("Case 3: E-F closed, A to F", noEF, A, F);
    runCase("Case 4: Original campus, A to A", original, A, A);
    return 0;
}
