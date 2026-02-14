/*
 * ============================================================
 *  PROBLEM: Number of Islands (LeetCode #200)
 *  Link: https://leetcode.com/problems/number-of-islands/
 *  Difficulty: 🟡 Medium (VERY frequently asked!)
 *  Pattern: GRAPH DFS/BFS ON GRID
 * ============================================================
 *
 *  STATEMENT:
 *  Given a 2D grid of '1's (land) and '0's (water), count islands.
 *  An island is surrounded by water and formed by connecting adjacent
 *  land cells horizontally or vertically.
 *
 *  THINK:
 *  Grid = graph. Each cell is a node. Adjacent cells = edges.
 *  Island = connected component of 1s.
 *  → Count connected components using DFS!
 * ============================================================
 */
#include <iostream>
#include <vector>
using namespace std;

void dfs(vector<vector<char>>& grid, int r, int c) {
    if (r < 0 || r >= grid.size() || c < 0 || c >= grid[0].size()) return;
    if (grid[r][c] != '1') return;   // water or already visited

    grid[r][c] = '0';   // mark visited (sink the island)

    // Explore 4 directions
    dfs(grid, r + 1, c);   // down
    dfs(grid, r - 1, c);   // up
    dfs(grid, r, c + 1);   // right
    dfs(grid, r, c - 1);   // left
}

int numIslands(vector<vector<char>>& grid) {
    int count = 0;

    for (int r = 0; r < grid.size(); r++) {
        for (int c = 0; c < grid[0].size(); c++) {
            if (grid[r][c] == '1') {
                dfs(grid, r, c);   // sink entire island
                count++;           // found one island
            }
        }
    }
    return count;
}

/*
 *  GRID AS GRAPH:
 *  → Each cell = node
 *  → 4-directional neighbors = edges
 *  → No need for adjacency list, just check bounds
 *  → Mark visited by changing '1' to '0' (no extra visited array!)
 *
 *  This "grid DFS" pattern appears in MANY problems:
 *  → Flood Fill (#733)
 *  → Max Area of Island (#695)
 *  → Surrounded Regions (#130)
 *  → Rotting Oranges (#994) — uses BFS instead
 *
 *  Time: O(m*n)   Space: O(m*n) worst case recursion depth
 */

int main() {
    vector<vector<char>> grid = {
        {'1','1','0','0','0'},
        {'1','1','0','0','0'},
        {'0','0','1','0','0'},
        {'0','0','0','1','1'}
    };
    cout << "Islands: " << numIslands(grid) << endl;   // 3
    return 0;
}
