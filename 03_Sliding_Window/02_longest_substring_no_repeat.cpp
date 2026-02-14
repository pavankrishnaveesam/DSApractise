/*
 * ============================================================
 *  PROBLEM: Longest Substring Without Repeating Characters (LeetCode #3)
 *  Link: https://leetcode.com/problems/longest-substring-without-repeating-characters/
 *  Difficulty: 🟡 Medium (VERY frequently asked!)
 *  Pattern: VARIABLE SIZE SLIDING WINDOW + HASHSET
 * ============================================================
 *
 *  STATEMENT:
 *  Given a string s, find the length of the longest substring
 *  without repeating characters.
 *
 *  Example:
 *  "abcabcbb" → 3 ("abc")
 *  "bbbbb"    → 1 ("b")
 *  "pwwkew"   → 3 ("wke")
 *
 * ============================================================
 *  THINK:
 *  Expand right. When we see a duplicate → shrink from left
 *  until the duplicate is removed. Track chars in a set.
 * ============================================================
 */

#include <iostream>
#include <string>
#include <unordered_set>
using namespace std;

int lengthOfLongestSubstring(string s) {
    unordered_set<char> window;   // chars currently in window
    int left = 0;
    int maxLen = 0;

    for (int right = 0; right < s.length(); right++) {
        // Shrink window until no duplicate
        while (window.count(s[right])) {
            window.erase(s[left]);
            left++;
        }

        window.insert(s[right]);
        maxLen = max(maxLen, right - left + 1);
    }

    return maxLen;
}

/*
 *  DRY RUN: "abcabcbb"
 *
 *  right=0 'a': window={a},       maxLen=1
 *  right=1 'b': window={a,b},     maxLen=2
 *  right=2 'c': window={a,b,c},   maxLen=3
 *  right=3 'a': duplicate! remove 'a', left=1
 *               window={b,c,a},   maxLen=3
 *  right=4 'b': duplicate! remove 'b', left=2
 *               window={c,a,b},   maxLen=3
 *  right=5 'c': duplicate! remove 'c', left=3
 *               window={a,b,c},   maxLen=3
 *  right=6 'b': duplicate! remove 'a', left=4. still dup!
 *               remove 'b', left=5. window={c,b}, maxLen=3
 *  right=7 'b': duplicate! remove 'c', left=6. remove 'b', left=7
 *               window={b},       maxLen=3
 *
 *  Answer: 3 ✅
 *
 *  Time: O(n) — each element added/removed from set at most once
 *  Space: O(min(n, 26)) — at most 26 lowercase letters in set
 *
 *  WHAT I LEARNED:
 *  → Variable window: right always expands, left shrinks when invalid
 *  → HashSet tracks "what's currently in my window"
 *  → This is the BLUEPRINT for many substring problems
 */

int main() {
    cout << lengthOfLongestSubstring("abcabcbb") << endl;   // 3
    cout << lengthOfLongestSubstring("bbbbb") << endl;      // 1
    cout << lengthOfLongestSubstring("pwwkew") << endl;     // 3
    return 0;
}
