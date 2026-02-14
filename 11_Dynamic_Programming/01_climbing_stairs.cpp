/*
 * ============================================================
 *  PROBLEM: Climbing Stairs (LeetCode #70)
 *  Link: https://leetcode.com/problems/climbing-stairs/
 *  Difficulty: 🟢 Easy
 *  Pattern: FIBONACCI-STYLE DP
 * ============================================================
 *
 *  STATEMENT:
 *  You can climb 1 or 2 steps. How many distinct ways to reach step n?
 *
 *  THINK:
 *  To reach step n, you came from step n-1 (1 step) or n-2 (2 steps).
 *  ways(n) = ways(n-1) + ways(n-2)   ← That's Fibonacci!
 * ============================================================
 */
#include <iostream>
#include <vector>
using namespace std;

// STEP 1: Recursion (O(2^n) — too slow)
int climb_recursive(int n) {
    if (n <= 2) return n;
    return climb_recursive(n-1) + climb_recursive(n-2);
}

// STEP 2: Memoization (O(n))
int climb_memo(int n, vector<int>& memo) {
    if (n <= 2) return n;
    if (memo[n] != -1) return memo[n];
    memo[n] = climb_memo(n-1, memo) + climb_memo(n-2, memo);
    return memo[n];
}

// STEP 3: Tabulation (O(n) time, O(n) space)
int climb_tab(int n) {
    if (n <= 2) return n;
    vector<int> dp(n + 1);
    dp[1] = 1;
    dp[2] = 2;
    for (int i = 3; i <= n; i++) {
        dp[i] = dp[i-1] + dp[i-2];
    }
    return dp[n];
}

// STEP 4: Space Optimized (O(1) space)
int climb_optimized(int n) {
    if (n <= 2) return n;
    int prev2 = 1, prev1 = 2;
    for (int i = 3; i <= n; i++) {
        int curr = prev1 + prev2;
        prev2 = prev1;
        prev1 = curr;
    }
    return prev1;
}

/*
 *  n=5:
 *  Step 1: 1 way
 *  Step 2: 2 ways (1+1, 2)
 *  Step 3: 3 ways (1+1+1, 1+2, 2+1)
 *  Step 4: 5 ways
 *  Step 5: 8 ways ✅
 *
 *  FOLLOW THE PIPELINE: recursive → memo → tab → optimize
 *  Don't skip steps until the pipeline is second nature.
 */

int main() {
    int n = 5;
    vector<int> memo(n + 1, -1);

    cout << "Recursive:  " << climb_recursive(n) << endl;
    cout << "Memoized:   " << climb_memo(n, memo) << endl;
    cout << "Tabulation: " << climb_tab(n) << endl;
    cout << "Optimized:  " << climb_optimized(n) << endl;
    return 0;
}
