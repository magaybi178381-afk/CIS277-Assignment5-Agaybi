#include <iostream>
#include <vector>

#include "GraphSearch.h"

using V = std::vector<Vertex>;
static int failures = 0, total = 0;

static void check(const char* name, bool ok) {
    ++total;
    std::cout << (ok ? "PASS: " : "FAIL: ") << name << "\n";
    if (!ok) ++failures;
}

int main() {
    const Vertex A = 0, B = 1, C = 2, D = 3, E = 4, F = 5;
    const std::vector<Edge> original = {{A, B}, {A, C}, {B, D}, {C, E}, {D, E}, {E, F}};
    const std::vector<Edge> noCE = {{A, B}, {A, C}, {B, D}, {D, E}, {E, F}};
    const std::vector<Edge> noEF = {{A, B}, {A, C}, {B, D}, {C, E}, {D, E}};

    Graph g = buildGraph(6, original);
    check("build: six rows", g.size() == 6);
    check("build: E neighbors sorted", g[E] == V({C, D, F}));
    check("build: two-way (F has E)", g[F] == V({E}));
    check("build: empty graph", buildGraph(0, {}).empty());
    Graph iso = buildGraph(3, {{0, 1}});
    check("build: isolated vertex keeps empty row", iso.size() == 3 && iso[2].empty());
    Graph dup = buildGraph(3, {{2, 0}, {0, 2}, {0, 2}, {1, 0}});
    check("build: duplicates/reversed deduped and sorted", dup[0] == V({1, 2}) && dup[2] == V({0}));

    check("case1 BFS", shortestPathBFS(g, A, F) == V({A, C, E, F}));
    check("case1 DFS", depthFirstOrder(g, A) == V({A, B, D, E, C, F}));
    Graph g2 = buildGraph(6, noCE);
    check("case2 BFS", shortestPathBFS(g2, A, F) == V({A, B, D, E, F}));
    check("case2 DFS", depthFirstOrder(g2, A) == V({A, B, D, E, F, C}));
    Graph g3 = buildGraph(6, noEF);
    check("case3 BFS empty", shortestPathBFS(g3, A, F).empty());
    check("case3 DFS", depthFirstOrder(g3, A) == V({A, B, D, E, C}));
    check("case4 BFS A to A", shortestPathBFS(g, A, A) == V({A}));
    check("case4 DFS", depthFirstOrder(g, A) == V({A, B, D, E, C, F}));

    Graph g5 = buildGraph(7, {{A, B}, {A, C}, {B, D}, {C, E}, {D, E}, {E, F}, {A, F}});
    check("own: shortcut A-F gives 1-walkway path", shortestPathBFS(g5, A, F) == V({A, F}));
    check("own: DFS excludes isolated G", depthFirstOrder(g5, A) == V({A, B, D, E, C, F}));
    check("own: path to isolated G is empty", shortestPathBFS(g5, A, 6).empty());
    check("own: DFS from isolated G is just G", depthFirstOrder(g5, 6) == V({6}));

    Graph before = g;
    shortestPathBFS(g, A, F);
    depthFirstOrder(g, A);
    check("graph unchanged after searches", g == before);
    check("repeat call gives same DFS", depthFirstOrder(g, A) == depthFirstOrder(g, A));

    std::cout << (total - failures) << "/" << total << " passed\n";
    return failures == 0 ? 0 : 1;
}
