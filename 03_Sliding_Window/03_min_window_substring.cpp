/*
 * ============================================================
 *  PROBLEM: Minimum Window Substring (LeetCode #76)
 *  Link: https://leetcode.com/problems/minimum-window-substring/
 *  Difficulty: 🔴 Hard
 *  Pattern: VARIABLE SLIDING WINDOW + FREQUENCY MAP
 * ============================================================
 *
 *  STATEMENT:
 *  Given strings s and t, find the minimum window in s that
 *  contains ALL characters of t (including duplicates).
 *
 *  Example:
 *  s = "ADOBECODEBANC", t = "ABC" → "BANC"
 *
 * ============================================================
 *  THINK:
 *  1. Count what we need (freq map of t)
 *  2. Expand right to include chars
 *  3. Once all chars covered → shrink left to minimize
 *  4. Track the smallest valid window
 * ============================================================
 */

#include <iostream>
#include <string>
#include <unordered_map>
#include <climits>
using namespace std;

string minWindow(string s, string t) {
    if (t.length() > s.length()) return "";

    unordered_map<char, int> need;     // what we need
    for (char c : t) need[c]++;

    int have = 0;                       // how many unique chars satisfied
    int required = need.size();         // how many unique chars we need

    int left = 0;
    int minLen = INT_MAX;
    int minStart = 0;

    unordered_map<char, int> window;   // what we have in current window

    for (int right = 0; right < s.length(); right++) {
        char c = s[right];
        window[c]++;

        // Check if this char is now fully satisfied
        if (need.count(c) && window[c] == need[c]) {
            have++;
        }

        // Shrink window while all chars are covered
        while (have == required) {
            // Update answer
            if (right - left + 1 < minLen) {
                minLen = right - left + 1;
                minStart = left;
            }

            // Remove left char from window
            char leftChar = s[left];
            window[leftChar]--;
            if (need.count(leftChar) && window[leftChar] < need[leftChar]) {
                have--;   // no longer satisfied
            }
            left++;
        }
    }

    return minLen == INT_MAX ? "" : s.substr(minStart, minLen);
}

/*
 *  DRY RUN: s = "ADOBECODEBANC", t = "ABC"
 *  need = {A:1, B:1, C:1}, required = 3
 *
 *  Expand until have==3, then shrink:
 *  ...window reaches "ADOBEC" (have=3) → shrink → "DOBEC" (lost A, have=2)
 *  ...expand to "DOBECODEBA" → found all again → shrink
 *  ...eventually find "BANC" (length 4) ← smallest ✅
 *
 *  Time: O(n)   Space: O(1) — at most 52 unique chars
 *
 *  WHAT I LEARNED:
 *  → This is the MASTER variable window problem
 *  → have/required counters avoid re-checking the entire map
 *  → Shrink WHILE valid (not IF) to find minimum
 */

int main() {
    cout << minWindow("ADOBECODEBANC", "ABC") << endl;  // "BANC"
    cout << minWindow("a", "a") << endl;                 // "a"
    cout << minWindow("a", "aa") << endl;                // ""
    return 0;
}
