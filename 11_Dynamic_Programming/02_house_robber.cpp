/*
 * ============================================================
 *  PROBLEM: House Robber (LeetCode #198)
 *  Link: https://leetcode.com/problems/house-robber/
 *  Difficulty: 🟡 Medium
 *  Pattern: 1D DP WITH CHOICE (rob or skip)
 * ============================================================
 *
 *  STATEMENT:
 *  Array of house values. Can't rob two adjacent houses.
 *  Find maximum money you can rob.
 *
 *  THINK:
 *  At each house: ROB it (skip previous) or SKIP it (keep previous best)
 *  dp[i] = max(dp[i-1], dp[i-2] + nums[i])
 *           skip this    rob this + best from 2 back
 * ============================================================
 */
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// STEP 1: Recursion
int rob_recursive(vector<int>& nums, int i) {
    if (i < 0) return 0;
    return max(
        rob_recursive(nums, i - 1),              // skip house i
        rob_recursive(nums, i - 2) + nums[i]     // rob house i
    );
}

// STEP 3: Tabulation (skipping memo — you get the idea)
int rob_tab(vector<int>& nums) {
    int n = nums.size();
    if (n == 0) return 0;
    if (n == 1) return nums[0];

    vector<int> dp(n);
    dp[0] = nums[0];
    dp[1] = max(nums[0], nums[1]);

    for (int i = 2; i < n; i++) {
        dp[i] = max(dp[i-1], dp[i-2] + nums[i]);
    }
    return dp[n-1];
}

// STEP 4: Space Optimized
int rob_optimized(vector<int>& nums) {
    int prev2 = 0, prev1 = 0;

    for (int num : nums) {
        int curr = max(prev1, prev2 + num);
        prev2 = prev1;
        prev1 = curr;
    }
    return prev1;
}

/*
 *  DRY RUN: [2, 7, 9, 3, 1]
 *
 *  dp[0] = 2
 *  dp[1] = max(2, 7) = 7
 *  dp[2] = max(7, 2+9) = 11    (rob houses 0 and 2)
 *  dp[3] = max(11, 7+3) = 11   (skip house 3)
 *  dp[4] = max(11, 11+1) = 12  (rob houses 0, 2, 4)
 *
 *  Answer: 12 ✅ (rob houses with values 2, 9, 1)
 *
 *  THIS IS THE DP "CHOICE" TEMPLATE:
 *  At each step: dp[i] = max(take, skip)
 *  This pattern appears in: Buy/Sell Stock, Paint Houses, etc.
 */

int main() {
    vector<int> nums = {2, 7, 9, 3, 1};
    cout << rob_tab(nums) << endl;        // 12
    cout << rob_optimized(nums) << endl;  // 12
    return 0;
}
