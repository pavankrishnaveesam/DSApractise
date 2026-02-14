/*
 * ============================================================
 *  PROBLEM: 0/1 Knapsack (Classic — no LeetCode number)
 *  Similar: Partition Equal Subset Sum (LeetCode #416)
 *  Difficulty: 🟡 Medium
 *  Pattern: 0/1 KNAPSACK DP
 * ============================================================
 *
 *  STATEMENT:
 *  Given n items with weights and values, and a knapsack capacity W.
 *  Each item can be included or excluded (0/1).
 *  Find maximum value that fits in the knapsack.
 *
 *  THINK:
 *  For each item: INCLUDE it (if it fits) or EXCLUDE it.
 *  This is the Subsets pattern but with optimization!
 *
 *  Recursion:
 *  solve(i, remaining_weight) =
 *      max(
 *          solve(i+1, remaining_weight),               // exclude item i
 *          values[i] + solve(i+1, remaining_weight - weights[i])  // include item i
 *      )
 * ============================================================
 */
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// STEP 1: Recursion
int knapsack_recursive(vector<int>& weights, vector<int>& values,
                        int i, int W) {
    if (i >= weights.size() || W <= 0) return 0;

    // Can't include if too heavy
    if (weights[i] > W) {
        return knapsack_recursive(weights, values, i+1, W);
    }

    return max(
        knapsack_recursive(weights, values, i+1, W),                // exclude
        values[i] + knapsack_recursive(weights, values, i+1, W - weights[i])  // include
    );
}

// STEP 3: Tabulation (2D)
int knapsack_tab(vector<int>& weights, vector<int>& values, int W) {
    int n = weights.size();
    // dp[i][w] = max value using items 0..i-1 with capacity w
    vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));

    for (int i = 1; i <= n; i++) {
        for (int w = 0; w <= W; w++) {
            dp[i][w] = dp[i-1][w];   // exclude item i

            if (weights[i-1] <= w) {
                dp[i][w] = max(dp[i][w],
                    values[i-1] + dp[i-1][w - weights[i-1]]);  // include item i
            }
        }
    }
    return dp[n][W];
}

/*
 *  DRY RUN: weights=[1,3,4,5], values=[1,4,5,7], W=7
 *
 *  dp table:
 *          W=0  W=1  W=2  W=3  W=4  W=5  W=6  W=7
 *  item 0:  0    0    0    0    0    0    0    0
 *  item 1:  0    1    1    1    1    1    1    1    (weight=1, val=1)
 *  item 2:  0    1    1    4    5    5    5    5    (weight=3, val=4)
 *  item 3:  0    1    1    4    5    6    6    9    (weight=4, val=5)
 *  item 4:  0    1    1    4    5    7    8    9    (weight=5, val=7)
 *
 *  Answer: dp[4][7] = 9 ✅ (items 2 and 3: weight=3+4=7, value=4+5=9)
 *
 *  0/1 KNAPSACK vs UNBOUNDED:
 *  → 0/1: Each item used once → dp[i-1][w-weight] (previous row)
 *  → Unbounded: Reuse allowed → dp[i][w-weight] (same row)
 *
 *  Time: O(n × W)   Space: O(n × W) → can optimize to O(W)
 */

int main() {
    vector<int> weights = {1, 3, 4, 5};
    vector<int> values  = {1, 4, 5, 7};
    int W = 7;

    cout << "Max value: " << knapsack_tab(weights, values, W) << endl;  // 9
    return 0;
}
