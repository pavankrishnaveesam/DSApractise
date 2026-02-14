/*
 * ============================================================
 *  RECURSION & BACKTRACKING — PATTERN GUIDE
 * ============================================================
 *
 *  ⚠️ THIS IS YOUR TURNING POINT ⚠️
 *  Master this and Trees, Graphs, DP all become accessible.
 *  Give up here and those topics stay locked forever.
 *
 * ============================================================
 *  PART 1: RECURSION — What it ACTUALLY is
 * ============================================================
 *
 *  Recursion = A function that calls itself with a SMALLER problem
 *              until it hits a base case.
 *
 *  EVERY recursive function has exactly TWO things:
 *  1. BASE CASE  → when to STOP (prevents infinite loop)
 *  2. RECURSIVE CASE → break problem into smaller version + call yourself
 *
 *  MENTAL MODEL — Don't trace every call. Think in TRUST:
 *  "If my function works for smaller inputs, it'll work for this input too"
 *
 *  Example: sum of array [3, 1, 4, 1]
 *  sum([3,1,4,1]) = 3 + sum([1,4,1])     ← trust sum works for smaller
 *                 = 3 + 1 + sum([4,1])
 *                 = 3 + 1 + 4 + sum([1])
 *                 = 3 + 1 + 4 + 1 + sum([])
 *                 = 3 + 1 + 4 + 1 + 0     ← base case: empty = 0
 *
 * ============================================================
 *  PART 2: BACKTRACKING — Recursion's powerful cousin
 * ============================================================
 *
 *  Backtracking = "Try all possibilities, undo bad choices"
 *
 *  THE PATTERN (memorize this skeleton):
 *  ───────────────────────────────────────────────────
 *  void backtrack(current_state, choices):
 *      if (goal_reached):
 *          save_result
 *          return
 *
 *      for each choice in choices:
 *          1. CHOOSE  → make the choice
 *          2. EXPLORE → backtrack(updated_state)
 *          3. UNCHOOSE → undo the choice (this is the "back" in backtracking)
 *  ───────────────────────────────────────────────────
 *
 *  PICTURE — A decision tree:
 *
 *  Start: []
 *        ├── choose 1 → [1]
 *        │     ├── choose 2 → [1,2]
 *        │     │     └── choose 3 → [1,2,3] ✅ (save!)
 *        │     │     └── UNCHOOSE 3 → [1,2]   (backtrack!)
 *        │     └── choose 3 → [1,3]
 *        │           └── choose 2 → [1,3,2] ✅
 *        │           └── UNCHOOSE 2 → [1,3]
 *        ├── choose 2 → [2]
 *        │     ├── ...
 *        └── choose 3 → [3]
 *              └── ...
 *
 *  WHEN TO USE BACKTRACKING:
 *  → "generate all" combinations/permutations/subsets
 *  → "find all valid" configurations (N-Queens, Sudoku)
 *  → constraint satisfaction problems
 *
 *  PRACTICE ORDER:
 *  01_recursion_basics.cpp     → Build recursion muscle    🟢 Easy
 *  02_subsets.cpp              → Choose/Skip pattern       🟡 Medium
 *  03_permutations.cpp         → Choose/Explore/Unchoose   🟡 Medium
 *  04_combination_sum.cpp      → Backtrack with conditions 🟡 Medium
 *  05_n_queens.cpp             → Full backtracking         🔴 Hard
 * ============================================================
 */

#include <iostream>
#include <vector>
#include <string>
using namespace std;

// ─────────────────────────────────────────────────────
// RECURSION BASICS — Build the muscle
// ─────────────────────────────────────────────────────

// Factorial: n! = n * (n-1)!
int factorial(int n) {
    if (n <= 1) return 1;       // base case
    return n * factorial(n - 1); // recursive case
}

// Power: x^n = x * x^(n-1)
int power(int x, int n) {
    if (n == 0) return 1;       // base case: x^0 = 1
    return x * power(x, n - 1);
}

// ─────────────────────────────────────────────────────
// BACKTRACKING TEMPLATE
// ─────────────────────────────────────────────────────
void backtrackTemplate(vector<int>& current, vector<vector<int>>& results,
                        vector<int>& choices, int start) {
    // Base case: goal reached
    if (/* some condition */) {
        results.push_back(current);
        return;
    }

    for (int i = start; i < choices.size(); i++) {
        current.push_back(choices[i]);        // 1. CHOOSE
        backtrackTemplate(current, results,
                          choices, i + 1);     // 2. EXPLORE
        current.pop_back();                    // 3. UNCHOOSE ← KEY!
    }
}

int main() {
    cout << "5! = " << factorial(5) << endl;     // 120
    cout << "2^10 = " << power(2, 10) << endl;   // 1024
    return 0;
}
