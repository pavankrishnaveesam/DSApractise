/*
 * ============================================================
 *  PROBLEM: Valid Anagram (LeetCode #242)
 *  Link: https://leetcode.com/problems/valid-anagram/
 *  Difficulty: 🟢 Easy
 *  Pattern: FREQUENCY COUNTING
 * ============================================================
 *
 *  STATEMENT:
 *  Given two strings s and t, return true if t is an anagram of s.
 *  (Anagram = rearrangement using all original letters exactly once)
 *
 *  Example:
 *  Input:  s = "anagram", t = "nagaram"  → Output: true
 *  Input:  s = "rat",     t = "car"      → Output: false
 *
 * ============================================================
 *  THINK BEFORE CODING:
 *
 *  Q: What makes two strings anagrams?
 *  A: Same characters, same frequencies, possibly different order.
 *
 *  Q: So I just need to...?
 *  A: Count chars in both and compare! Or count up for s, count down for t.
 * ============================================================
 */

#include <iostream>
#include <string>
#include <unordered_map>
using namespace std;

// ─────────────────────────────────────────────────────
// APPROACH 1 — O(n) time, O(1) space (fixed 26 chars)
// Use an array of 26 (since only lowercase letters)
// ─────────────────────────────────────────────────────
bool isAnagram_array(string s, string t) {
    if (s.length() != t.length()) return false;   // quick check!

    int freq[26] = {0};   // 26 lowercase letters

    for (int i = 0; i < s.length(); i++) {
        freq[s[i] - 'a']++;   // count UP for s
        freq[t[i] - 'a']--;   // count DOWN for t
    }

    for (int i = 0; i < 26; i++) {
        if (freq[i] != 0) return false;   // mismatch!
    }
    return true;
}

// ─────────────────────────────────────────────────────
// APPROACH 2 — O(n) time, O(n) space (HashMap — works for Unicode too)
// ─────────────────────────────────────────────────────
bool isAnagram_map(string s, string t) {
    if (s.length() != t.length()) return false;

    unordered_map<char, int> freq;

    for (char c : s) freq[c]++;
    for (char c : t) freq[c]--;

    for (auto& [ch, count] : freq) {
        if (count != 0) return false;
    }
    return true;
}

/*
 * ─────────────────────────────────────────────────────
 *  DRY RUN: s = "anagram", t = "nagaram"
 *
 *  After counting s:  a=3, n=1, g=1, r=1, m=1
 *  After subtracting t: n-1, a-1, g-1, a-1, r-1, a-1, m-1
 *  All zeros → true ✅
 *
 *  TIP: The freq[c] - 'a'] trick:
 *  'a' - 'a' = 0 (index 0)
 *  'b' - 'a' = 1 (index 1)
 *  'z' - 'a' = 25 (index 25)
 *  → Maps each char to an array index. Very common trick!
 *
 *  WHAT I LEARNED:
 *  → "Same elements, different order" → Frequency counting
 *  → For lowercase only → int[26] is cleaner than HashMap
 *  → Always check length first (quick fail = good habit)
 * ─────────────────────────────────────────────────────
 */

int main() {
    cout << (isAnagram_array("anagram", "nagaram") ? "true" : "false") << endl;
    cout << (isAnagram_array("rat", "car") ? "true" : "false") << endl;
    return 0;
}
