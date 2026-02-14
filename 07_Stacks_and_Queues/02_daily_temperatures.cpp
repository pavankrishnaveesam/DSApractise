/*
 * ============================================================
 *  PROBLEM: Daily Temperatures (LeetCode #739)
 *  Link: https://leetcode.com/problems/daily-temperatures/
 *  Difficulty: 🟡 Medium
 *  Pattern: MONOTONIC STACK
 * ============================================================
 *
 *  STATEMENT:
 *  Given daily temperatures, for each day find how many days
 *  you have to wait until a warmer temperature. 0 if none.
 *
 *  Example:
 *  Input:  [73,74,75,71,69,72,76,73]
 *  Output: [1, 1, 4, 2, 1, 1, 0, 0]
 * ============================================================
 */
#include <iostream>
#include <vector>
#include <stack>
using namespace std;

vector<int> dailyTemperatures(vector<int>& temperatures) {
    int n = temperatures.size();
    vector<int> result(n, 0);
    stack<int> st;   // stores indices of days waiting for warmer

    for (int i = 0; i < n; i++) {
        while (!st.empty() && temperatures[i] > temperatures[st.top()]) {
            int prevDay = st.top(); st.pop();
            result[prevDay] = i - prevDay;   // days waited
        }
        st.push(i);
    }
    return result;
}

/*
 *  This is the SAME monotonic stack pattern as "next greater element"
 *  but instead of storing the value, we store the INDEX DIFFERENCE.
 *
 *  Time: O(n)   Space: O(n)
 */

int main() {
    vector<int> temps = {73,74,75,71,69,72,76,73};
    auto result = dailyTemperatures(temps);
    for (int x : result) cout << x << " ";  // 1 1 4 2 1 1 0 0
    cout << endl;
    return 0;
}
