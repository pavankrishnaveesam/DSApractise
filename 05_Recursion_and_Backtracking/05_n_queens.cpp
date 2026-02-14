/*
 * ============================================================
 *  PROBLEM: N-Queens (LeetCode #51)
 *  Link: https://leetcode.com/problems/n-queens/
 *  Difficulty: 🔴 Hard
 *  Pattern: BACKTRACKING — THE CLASSIC
 * ============================================================
 *
 *  🎯 YOU GAVE UP ON THIS BEFORE. NOT THIS TIME.
 *     By now you know the Choose-Explore-Unchoose skeleton.
 *     N-Queens is EXACTLY that skeleton + 3 simple validity checks.
 *
 *  STATEMENT:
 *  Place n queens on an n×n chessboard such that no two queens
 *  attack each other (same row, column, or diagonal).
 *
 *  Example (n=4):
 *  . Q . .      . . Q .
 *  . . . Q      Q . . .
 *  Q . . .      . . . Q
 *  . . Q .      . Q . .
 *
 * ============================================================
 *  THINK:
 *
 *  Place queens ROW BY ROW (one per row guarantees no row conflicts).
 *  For each row, try each column.
 *  Check: is this column safe? is this diagonal safe?
 *
 *  A queen attacks on:
 *  - Same column: col[c] is taken
 *  - Diagonal ↘:  (row - col) is same for all cells on this diagonal
 *  - Diagonal ↗:  (row + col) is same for all cells on this anti-diagonal
 *
 *  That's it. Three sets to track. The rest is standard backtracking.
 * ============================================================
 */

#include <iostream>
#include <vector>
#include <unordered_set>
#include <string>
using namespace std;

class Solution {
    unordered_set<int> cols;        // columns with queens
    unordered_set<int> diag1;       // row - col (diagonal ↘)
    unordered_set<int> diag2;       // row + col (anti-diagonal ↗)
    vector<vector<string>> results;

    void backtrack(int row, int n, vector<string>& board) {
        if (row == n) {                     // placed queens in all rows!
            results.push_back(board);
            return;
        }

        for (int col = 0; col < n; col++) {
            // IS THIS POSITION SAFE?
            if (cols.count(col) || diag1.count(row - col) || diag2.count(row + col)) {
                continue;   // not safe, skip
            }

            // CHOOSE — place queen
            board[row][col] = 'Q';
            cols.insert(col);
            diag1.insert(row - col);
            diag2.insert(row + col);

            // EXPLORE — try next row
            backtrack(row + 1, n, board);

            // UNCHOOSE — remove queen (backtrack!)
            board[row][col] = '.';
            cols.erase(col);
            diag1.erase(row - col);
            diag2.erase(row + col);
        }
    }

public:
    vector<vector<string>> solveNQueens(int n) {
        vector<string> board(n, string(n, '.'));
        backtrack(0, n, board);
        return results;
    }
};

/*
 *  DRY RUN: n = 4
 *
 *  Row 0: try col 0 → place Q at (0,0)
 *    Row 1: col 0 blocked (col), col 1 blocked (diag), try col 2 → place (1,2)
 *      Row 2: all blocked! → BACKTRACK to row 1
 *    Row 1: try col 3 → place (1,3)
 *      Row 2: try col 1 → place (2,1)
 *        Row 3: all blocked! → BACKTRACK
 *      Row 2: try col 2 → blocked (diag)
 *      BACKTRACK to row 0
 *
 *  Row 0: try col 1 → place Q at (0,1)
 *    Row 1: try col 3 → place (1,3)
 *      Row 2: try col 0 → place (2,0)
 *        Row 3: try col 2 → place (3,2)
 *          → ALL 4 PLACED! SAVE! ✅
 *
 *  Solution 1:
 *  . Q . .
 *  . . . Q
 *  Q . . .
 *  . . Q .
 *
 *  DIAGONAL TRICK EXPLAINED:
 *  ─────────────────────────
 *      col: 0  1  2  3
 *  row 0:   0  1  2  3    (row-col): 0 -1 -2 -3
 *  row 1:   1  0 -1 -2    (row+col): 1  2  3  4
 *  row 2:   2  1  0 -1
 *  row 3:   3  2  1  0
 *
 *  Same (row-col) = same ↘ diagonal
 *  Same (row+col) = same ↗ diagonal
 *
 *  WHAT I LEARNED:
 *  → N-Queens = standard backtracking + validity check
 *  → The "hard" part is just knowing the diagonal trick
 *  → Place row by row → automatically no row conflicts
 *  → 3 sets (cols, diag1, diag2) give O(1) validity checks
 *
 *  Time: O(n!)   Space: O(n²) for the board
 */

int main() {
    Solution sol;
    auto result = sol.solveNQueens(4);

    cout << "Number of solutions: " << result.size() << endl;
    for (int s = 0; s < result.size(); s++) {
        cout << "\nSolution " << s + 1 << ":" << endl;
        for (string& row : result[s]) {
            cout << row << endl;
        }
    }
    return 0;
}
