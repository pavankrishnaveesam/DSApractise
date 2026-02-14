/*
 * ============================================================
 *  GRAPHS — PATTERN GUIDE
 * ============================================================
 *
 *  WHAT IS A GRAPH:
 *  Nodes (vertices) connected by edges. Unlike trees:
 *  - Can have CYCLES
 *  - Can be DIRECTED or UNDIRECTED
 *  - No single root
 *
 *  REPRESENTATION:
 *  ───────────────────────────────────────────────────
 *  ADJACENCY LIST (most common, use this):
 *
 *  0 → [1, 2]     means: 0 connects to 1 and 2
 *  1 → [0, 3]
 *  2 → [0]
 *  3 → [1]
 *
 *  In C++:
 *  vector<vector<int>> graph(n);
 *  graph[0].push_back(1);  // edge from 0 to 1
 *  graph[1].push_back(0);  // edge from 1 to 0 (undirected)
 *  ───────────────────────────────────────────────────
 *
 *  THE 2 CORE TRAVERSALS (same as trees, but need "visited" set):
 *
 *  1. DFS — Go deep, use recursion or stack
 *     → "find path", "detect cycle", "connected components"
 *
 *  2. BFS — Go level by level, use queue
 *     → "shortest path (unweighted)", "level by level"
 *
 *  KEY DIFFERENCE FROM TREES:
 *  Graphs can have cycles → you MUST track visited nodes!
 *
 *  KEY PATTERNS:
 *  1. Connected Components → DFS/BFS from unvisited nodes
 *  2. Cycle Detection → track "in current path" vs "visited"
 *  3. Topological Sort → for DAGs (directed acyclic graphs)
 *  4. Shortest Path → BFS (unweighted), Dijkstra (weighted)
 *
 *  ───────────────────────────────────────────────────
 *  PRACTICE ORDER:
 *  01_number_of_islands.cpp    → BFS/DFS grid           🟡 Medium
 *  02_clone_graph.cpp          → DFS + HashMap           🟡 Medium
 *  03_course_schedule.cpp      → Cycle detection + Topo  🟡 Medium
 *  04_word_ladder.cpp          → BFS shortest path       🔴 Hard
 * ============================================================
 */

#include <iostream>
#include <vector>
#include <queue>
#include <unordered_set>
using namespace std;

// ─────────────────────────────────────────────────────
// DFS TEMPLATE (Adjacency List)
// ─────────────────────────────────────────────────────
void dfs(int node, vector<vector<int>>& graph, vector<bool>& visited) {
    visited[node] = true;
    cout << node << " ";

    for (int neighbor : graph[node]) {
        if (!visited[neighbor]) {
            dfs(neighbor, graph, visited);
        }
    }
}

// ─────────────────────────────────────────────────────
// BFS TEMPLATE (Adjacency List)
// ─────────────────────────────────────────────────────
void bfs(int start, vector<vector<int>>& graph) {
    vector<bool> visited(graph.size(), false);
    queue<int> q;

    q.push(start);
    visited[start] = true;

    while (!q.empty()) {
        int node = q.front(); q.pop();
        cout << node << " ";

        for (int neighbor : graph[node]) {
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                q.push(neighbor);
            }
        }
    }
}

// ─────────────────────────────────────────────────────
// COUNT CONNECTED COMPONENTS
// ─────────────────────────────────────────────────────
int countComponents(int n, vector<vector<int>>& graph) {
    vector<bool> visited(n, false);
    int components = 0;

    for (int i = 0; i < n; i++) {
        if (!visited[i]) {
            dfs(i, graph, visited);    // visit entire component
            components++;
            cout << "| ";              // visual separator
        }
    }
    return components;
}

int main() {
    // Graph: 0-1-2, 3-4 (two components)
    int n = 5;
    vector<vector<int>> graph(n);
    graph[0].push_back(1); graph[1].push_back(0);
    graph[1].push_back(2); graph[2].push_back(1);
    graph[3].push_back(4); graph[4].push_back(3);

    cout << "DFS from 0: ";
    vector<bool> visited(n, false);
    dfs(0, graph, visited);
    cout << endl;

    cout << "BFS from 0: ";
    bfs(0, graph);
    cout << endl;

    cout << "Components: ";
    int count = countComponents(n, graph);
    cout << "\nTotal: " << count << endl;   // 2

    return 0;
}
