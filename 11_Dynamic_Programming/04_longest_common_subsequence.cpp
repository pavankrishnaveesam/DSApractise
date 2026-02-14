/*
 * ============================================================
 *  PROBLEM: Longest Common Subsequence (LeetCode #1143)
 *  Link: https://leetcode.com/problems/longest-common-subsequence/
 *  Difficulty: 🟡 Medium
 *  Pattern: 2D DP (CLASSIC)
 * ============================================================
 *
 *  STATEMENT:
 *  Given two strings, find the length of their longest common
 *  subsequence. (Subsequence = can skip chars but maintain order)
 *
 *  Example:
 *  "abcde", "ace" → 3 (ace)
 *
 *  THINK:
 *  Compare char by char:
 *  - If chars MATCH: 1 + LCS of remaining
 *  - If chars DON'T match: max of (skip from s1, skip from s2)
 *
 *  This naturally creates a 2D table.
 * ============================================================
 */
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

// STEP 1: Recursion
int lcs_recursive(string& s1, string& s2, int i, int j) {
    if (i >= s1.length() || j >= s2.length()) return 0;

    if (s1[i] == s2[j]) {
        return 1 + lcs_recursive(s1, s2, i+1, j+1);   // match! move both
    }
    return max(
        lcs_recursive(s1, s2, i+1, j),    // skip char from s1
        lcs_recursive(s1, s2, i, j+1)     // skip char from s2
    );
}

// STEP 3: Tabulation (2D)
int lcs_tab(string& s1, string& s2) {
    int m = s1.length(), n = s2.length();
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));

    for (int i = m - 1; i >= 0; i--) {
        for (int j = n - 1; j >= 0; j--) {
            if (s1[i] == s2[j]) {
                dp[i][j] = 1 + dp[i+1][j+1];
            } else {
                dp[i][j] = max(dp[i+1][j], dp[i][j+1]);
            }
        }
    }
    return dp[0][0];
}

/*
 *  DRY RUN: s1 = "abcde", s2 = "ace"
 *
 *  DP Table (filled bottom-right to top-left):
 *
 *        a  c  e  ""
 *   a  [ 3  2  1  0 ]
 *   b  [ 2  2  1  0 ]
 *   c  [ 2  2  1  0 ]
 *   d  [ 1  1  1  0 ]
 *   e  [ 1  1  1  0 ]
 *   "" [ 0  0  0  0 ]
 *
 *  dp[0][0] = 3 ✅ (LCS is "ace")
 *
 *  HOW TO READ THE TABLE:
 *  dp[i][j] = LCS of s1[i..end] and s2[j..end]
 *
 *  s1[0]='a' == s2[0]='a' → 1 + dp[1][1] = 1 + 2 = 3
 *  s1[1]='b' != s2[1]='c' → max(dp[2][1], dp[1][2]) = max(2, 1) = 2
 *
 *  2D DP PATTERN appears in:
 *  → Edit Distance (#72)
 *  → Longest Palindromic Subsequence (#516)
 *  → Minimum Path Sum (#64)
 *
 *  Time: O(m×n)   Space: O(m×n) → can optimize to O(min(m,n))
 */

int main() {
    string s1 = "abcde", s2 = "ace";
    cout << lcs_tab(s1, s2) << endl;   // 3
    return 0;
}
