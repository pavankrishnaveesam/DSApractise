/*
 * ============================================================
 *  PROBLEM: Coin Change (LeetCode #322)
 *  Link: https://leetcode.com/problems/coin-change/
 *  Difficulty: 🟡 Medium
 *  Pattern: UNBOUNDED KNAPSACK DP
 * ============================================================
 *
 *  STATEMENT:
 *  Given coin denominations and an amount, find the MINIMUM number
 *  of coins to make that amount. Return -1 if impossible.
 *
 *  Example:
 *  coins = [1,5,11], amount = 15 → 3 (5+5+5, NOT 11+1+1+1+1)
 *
 *  THINK:
 *  For each amount, try each coin and take the minimum.
 *  dp[amount] = min(dp[amount - coin] + 1) for each coin
 * ============================================================
 */
#include <iostream>
#include <vector>
#include <climits>
#include <algorithm>
using namespace std;

// STEP 1: Recursion
int coinChange_recursive(vector<int>& coins, int amount) {
    if (amount == 0) return 0;
    if (amount < 0) return -1;

    int minCoins = INT_MAX;
    for (int coin : coins) {
        int result = coinChange_recursive(coins, amount - coin);
        if (result != -1) {
            minCoins = min(minCoins, result + 1);
        }
    }
    return minCoins == INT_MAX ? -1 : minCoins;
}

// STEP 3: Tabulation
int coinChange_tab(vector<int>& coins, int amount) {
    vector<int> dp(amount + 1, amount + 1);   // fill with "impossible"
    dp[0] = 0;   // 0 coins needed for amount 0

    for (int a = 1; a <= amount; a++) {
        for (int coin : coins) {
            if (coin <= a) {
                dp[a] = min(dp[a], dp[a - coin] + 1);
            }
        }
    }

    return dp[amount] > amount ? -1 : dp[amount];
}

/*
 *  DRY RUN: coins = [1, 5, 11], amount = 15
 *
 *  dp[0] = 0
 *  dp[1] = dp[0]+1 = 1     (1)
 *  dp[2] = dp[1]+1 = 2     (1+1)
 *  dp[3] = dp[2]+1 = 3     (1+1+1)
 *  dp[4] = dp[3]+1 = 4     (1+1+1+1)
 *  dp[5] = min(dp[4]+1, dp[0]+1) = 1    (5)
 *  dp[6] = min(dp[5]+1, dp[1]+1) = 2    (5+1)
 *  ...
 *  dp[10] = min(dp[9]+1, dp[5]+1) = 2   (5+5)
 *  dp[11] = min(dp[10]+1, dp[6]+1, dp[0]+1) = 1  (11)
 *  ...
 *  dp[15] = min(dp[14]+1, dp[10]+1, dp[4]+1)
 *         = min(5, 3, 5) = 3  (5+5+5) ✅
 *
 *  NOTE: Greedy (take biggest coin first) gives 11+1+1+1+1 = 5 coins.
 *  DP gives the OPTIMAL answer: 5+5+5 = 3 coins.
 *  This is why DP > Greedy for some problems!
 *
 *  Time: O(amount × coins)   Space: O(amount)
 */

int main() {
    vector<int> coins = {1, 5, 11};
    cout << coinChange_tab(coins, 15) << endl;   // 3
    cout << coinChange_tab(coins, 3) << endl;    // 3
    return 0;
}
