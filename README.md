# CIS-277 Assignment 5: Campus Graph Search with BFS and DFS

## Student
Name: Marc Agaybi

## Design

**Initial plan and predictions (written before implementation)**
**Building the graph.** Make one empty row per vertex. For each pair `(u, v)`, push `v` onto row `u` and `u` onto row `v`. Afterward, sort each row and remove duplicates, so repeated or reversed input edges appear once and neighbors are in ascending order.

**BFS plan.** The `std::queue<Vertex>` holds discovered vertices whose neighbors have not yet been examined. A vertex is marked visited when it is pushed, and its parent is recorded at that moment (first discovery). Once the goal is found, follow parents back to the start and reverse. If the queue empties first, return an empty vector. `start == goal` returns `{start}`.

**DFS plan.** A recursive helper marks the vertex and records it on entry, then loops over neighbors in ascending order, recursing on unseen ones. When a branch has no unseen neighbors, its call returns to the caller, which continues with its next neighbor.

**Graph (IDs A=0 … F=5):**
```
A -- B        A: B, C      D: B, E
|    |        B: A, D      E: C, D, F
C    D        C: A, E      F: E
 \  /         
  E -- F
```

**PREDICTIONS (not program output):**
- BFS queue trace: after A → `[B, C]`; after B → `[C, D]`; after C → `[D, E]`.
- BFS path A to F: `A → C → E → F` (3 walkways).
- DFS order from A: `A, B, D, E, C, F`.
- First DFS call to finish: `dfs(C)` (both neighbors A and E are marked). The call that resumes is `dfs(E)`, which then skips D (marked) and visits F.

**Reuse from the in-class BFS exercise**
_[Edit this to match your own work.]_ I adapted the queue / visited / parent structure from the in-class BFS exercise. **Changed:** it now works on `Vertex` IDs with the required `Graph` type; it returns the route in travel order (parents followed back and reversed); it returns an empty vector for unreachable goals and `{start}` when start equals goal; and `buildGraph` creates sorted, de-duplicated, two-way neighbor lists. DFS is new.

## How to Compile
```
g++ -std=c++23 -Wall -Wextra -pedantic main.cpp GraphSearch.cpp -o campus_search
g++ -std=c++23 -Wall -Wextra -pedantic -I. tests/student_tests.cpp GraphSearch.cpp -o student_tests
```

## How to Run
```
./campus_search
./student_tests
```
(PowerShell: `.\campus_search.exe`, `.\student_tests.exe`)

## Tests and Results
**ACTUAL results** (program output; both programs compiled with no warnings):

| Case | Input | Expected | Actual | Result |
|---|---|---|---|---|
| 1 | Original, A to F | BFS A→C→E→F (3); DFS A,B,D,E,C,F | same | PASS |
| 2 | C–E closed, A to F | BFS A→B→D→E→F (4); DFS A,B,D,E,F,C | same | PASS |
| 3 | E–F closed, A to F | BFS empty; DFS A,B,D,E,C | same | PASS |
| 4 | Original, A to A | BFS A (0); DFS A,B,D,E,C,F | same | PASS |
| Own | Add A–F and isolated G (7 vertices), A to F | BFS A→F; DFS A,B,D,E,C,F (no G); A to G empty | same | PASS |
| Build | Duplicate/reversed edges, isolated vertex, empty graph | sorted, unique rows; isolated row empty; 0 rows | same | PASS |
| Unchanged | Graph compared before/after searches | equal | equal | PASS |

`student_tests`: 20/20 passed.

Assignment 5 Validator result: all checks passed

## Analysis Questions
**1. Why does C remain ahead of D after BFS processes B? How does this affect E's parent?**
BFS is first-in, first-out. A enqueued B and C, so C entered the queue before D (which B discovers later). The queue is `[C, D]` after B. C is therefore processed first and discovers E, making C the parent of E. When D later looks at E it is already visited, so the parent is not overwritten. That gives the shortest route A→C→E.

**2. What does the DFS call for C do when both neighbors are marked? Which call resumes?**
`dfs(C)` checks A and E, finds both visited, does nothing, and returns. On the original map, `dfs(E)` resumes: it skips D (marked) and visits F.

**3. Complexity** (V vertices, E edges)
- BFS: time O(V + E); every vertex is enqueued at most once and each adjacency entry is examined once. Auxiliary space O(V): `visited`, `parent`, queue (at most V), and the returned path (at most V).
- DFS: time O(V + E). Auxiliary space O(V): `visited`, recursion stack (depth up to V on a path-like graph), and the returned order.
- Building the graph also costs O(V + E log E) for the per-row sorts.

## AI Use
I used Claude after writing my plan to draft the code and tests. I had it draft the README, and I edited the parts specific to my work. I checked the result by compiling with the required flags, comparing all four required cases to the expected table, running my 20 tests, and running the Assignment 5 Validator.

Design choice: BFS marks a vertex and saves its parent when it is enqueued. Case 1 tests this, since E must keep C as its parent, giving A, C, E, F.

What I learned: sorting and de-duplicating neighbors in buildGraph is what makes DFS order the same every run.
