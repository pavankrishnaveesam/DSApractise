/*
 * ============================================================
 *  DYNAMIC PROGRAMMING — PATTERN GUIDE
 * ============================================================
 *
 *  🎯 YOU GAVE UP ON DP BEFORE. Here's why it will be different:
 *
 *  DP is NOT about being a genius.
 *  DP is a 3-STEP PIPELINE you can follow mechanically:
 *
 *  ┌─────────────────┐     ┌──────────────────┐     ┌─────────────┐
 *  │  1. RECURSION    │ →   │  2. MEMOIZATION  │ →   │ 3. TABULATION│
 *  │  (brute force)   │     │  (add cache)     │     │  (bottom-up) │
 *  │  O(2^n)          │     │  O(n) or O(n²)   │     │  O(n) or O(n²)│
 *  └─────────────────┘     └──────────────────┘     └─────────────┘
 *
 *  STEP 1: Write the naive recursive solution (you know this from Floor 5!)
 *  STEP 2: Add a cache (memo) to avoid re-computing → instant speedup
 *  STEP 3: Convert to iterative (optional, but shows mastery)
 *
 * ============================================================
 *  WHEN IS A PROBLEM DP?
 *
 *  Two conditions:
 *  1. OPTIMAL SUBSTRUCTURE: optimal solution uses optimal sub-solutions
 *  2. OVERLAPPING SUBPROBLEMS: same sub-problems are solved repeatedly
 *
 *  SMELL TEST — Look for these words:
 *  → "minimum/maximum" cost/path/profit
 *  → "count the number of ways"
 *  → "can you reach/achieve"
 *  → "longest/shortest" subsequence
 *
 * ============================================================
 *  THE 5 DP PATTERNS:
 *
 *  1. FIBONACCI-STYLE (1D)
 *     → dp[i] depends on dp[i-1], dp[i-2]
 *     → Climbing Stairs, House Robber
 *
 *  2. 0/1 KNAPSACK
 *     → For each item: include or exclude
 *     → Subset Sum, Partition Equal Subset
 *
 *  3. UNBOUNDED KNAPSACK
 *     → Items can be reused
 *     → Coin Change, Rod Cutting
 *
 *  4. LONGEST COMMON SUBSEQUENCE (2D)
 *     → Compare two sequences
 *     → LCS, Edit Distance
 *
 *  5. DP ON INTERVALS / STRINGS
 *     → Palindrome problems, Matrix Chain
 *
 * ============================================================
 *  PRACTICE ORDER:
 *  01_climbing_stairs.cpp      → Fibonacci-style       🟢 Easy
 *  02_house_robber.cpp         → 1D DP with choice     🟡 Medium
 *  03_coin_change.cpp          → Unbounded knapsack     🟡 Medium
 *  04_longest_common_subseq.cpp→ 2D DP                 🟡 Medium
 *  05_01_knapsack.cpp          → Classic 0/1 knapsack   🟡 Medium
 * ============================================================
 */

#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

// ─────────────────────────────────────────────────────
// THE PIPELINE DEMO: Fibonacci
// ─────────────────────────────────────────────────────

// STEP 1: Pure Recursion — O(2^n) 🔥
int fib_recursive(int n) {
    if (n <= 1) return n;
    return fib_recursive(n-1) + fib_recursive(n-2);
}
/*
 * fib(5) calls fib(4) and fib(3)
 * fib(4) calls fib(3) and fib(2)   ← fib(3) computed AGAIN!
 * fib(3) calls fib(2) and fib(1)   ← fib(2) computed AGAIN!
 *
 * Same work repeated → OVERLAPPING SUBPROBLEMS → needs DP!
 */

// STEP 2: Memoization (Top-Down) — O(n) ✅
int fib_memo(int n, unordered_map<int,int>& cache) {
    if (n <= 1) return n;
    if (cache.count(n)) return cache[n];   // already computed!

    cache[n] = fib_memo(n-1, cache) + fib_memo(n-2, cache);
    return cache[n];
}
/*
 * SAME recursive code + 2 lines for cache.
 * Each subproblem computed ONCE → O(n)
 */

// STEP 3: Tabulation (Bottom-Up) — O(n), no recursion stack
int fib_tabulation(int n) {
    if (n <= 1) return n;

    vector<int> dp(n + 1);
    dp[0] = 0;
    dp[1] = 1;

    for (int i = 2; i <= n; i++) {
        dp[i] = dp[i-1] + dp[i-2];
    }
    return dp[n];
}

// STEP 3b: Space Optimized — O(1) space!
int fib_optimized(int n) {
    if (n <= 1) return n;

    int prev2 = 0, prev1 = 1;
    for (int i = 2; i <= n; i++) {
        int curr = prev1 + prev2;
        prev2 = prev1;
        prev1 = curr;
    }
    return prev1;
}

/*
 *  THE DP PIPELINE SUMMARY:
 *  ────────────────────────
 *  1. Recursive: Easy to write, O(2^n) → TLE
 *  2. + Memo:    Add cache, O(n) → Accepted
 *  3. Tabulate:  Remove recursion, O(n) → Fastest
 *  4. Optimize:  Reduce space if only need last few values
 *
 *  ALWAYS start with Step 1. Don't try to write tabulation directly.
 *  Get the recursion right → memo is trivial → tabulation is mechanical.
 */

int main() {
    int n = 10;
    unordered_map<int,int> cache;

    cout << "Recursive:  " << fib_recursive(n) << endl;     // 55
    cout << "Memoized:   " << fib_memo(n, cache) << endl;    // 55
    cout << "Tabulation: " << fib_tabulation(n) << endl;     // 55
    cout << "Optimized:  " << fib_optimized(n) << endl;      // 55

    return 0;
}
