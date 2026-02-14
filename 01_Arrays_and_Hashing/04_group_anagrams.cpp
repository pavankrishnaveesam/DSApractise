/*
 * ============================================================
 *  PROBLEM: Group Anagrams (LeetCode #49)
 *  Link: https://leetcode.com/problems/group-anagrams/
 *  Difficulty: 🟡 Medium
 *  Pattern: HASHMAP WITH CUSTOM KEY
 * ============================================================
 *
 *  STATEMENT:
 *  Given an array of strings, group the anagrams together.
 *
 *  Example:
 *  Input:  ["eat","tea","tan","ate","nat","bat"]
 *  Output: [["bat"],["nat","tan"],["ate","eat","tea"]]
 *
 * ============================================================
 *  THINK BEFORE CODING:
 *
 *  Q: When are two strings anagrams?
 *  A: When they have the same characters in the same frequency.
 *
 *  Q: How do I "group" things?
 *  A: I need a common KEY for all anagrams.
 *     If I sort each string, all anagrams become the same string!
 *     "eat" → "aet", "tea" → "aet", "ate" → "aet"
 *
 *  Q: So the approach is?
 *  A: HashMap where KEY = sorted string, VALUE = list of original strings
 * ============================================================
 */

#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <algorithm>
using namespace std;

// ─────────────────────────────────────────────────────
// OPTIMAL — O(n * k log k) time, O(n * k) space
// where n = number of strings, k = max length of a string
// ─────────────────────────────────────────────────────
vector<vector<string>> groupAnagrams(vector<string>& strs) {
    unordered_map<string, vector<string>> groups;

    for (string& s : strs) {
        string key = s;
        sort(key.begin(), key.end());   // "eat" → "aet"

        groups[key].push_back(s);       // group by sorted key
    }

    // Collect all groups
    vector<vector<string>> result;
    for (auto& [key, group] : groups) {
        result.push_back(group);
    }
    return result;
}

/*
 * ─────────────────────────────────────────────────────
 *  DRY RUN: ["eat","tea","tan","ate","nat","bat"]
 *
 *  "eat" → sort → "aet" → groups["aet"] = ["eat"]
 *  "tea" → sort → "aet" → groups["aet"] = ["eat","tea"]
 *  "tan" → sort → "ant" → groups["ant"] = ["tan"]
 *  "ate" → sort → "aet" → groups["aet"] = ["eat","tea","ate"]
 *  "nat" → sort → "ant" → groups["ant"] = ["tan","nat"]
 *  "bat" → sort → "abt" → groups["abt"] = ["bat"]
 *
 *  Result: [["eat","tea","ate"], ["tan","nat"], ["bat"]] ✅
 *
 *  WHAT I LEARNED:
 *  → "Group by similarity" → HashMap with a clever KEY
 *  → Sorting a string gives a canonical form for anagrams
 *  → HashMap values can be vectors (lists)!
 *  → This is a BIG pattern: transform data into a key that
 *    captures what makes elements "equivalent"
 * ─────────────────────────────────────────────────────
 */

int main() {
    vector<string> strs = {"eat","tea","tan","ate","nat","bat"};
    auto result = groupAnagrams(strs);

    for (auto& group : result) {
        cout << "[";
        for (int i = 0; i < group.size(); i++) {
            cout << group[i] << (i < group.size()-1 ? ", " : "");
        }
        cout << "]" << endl;
    }
    return 0;
}
