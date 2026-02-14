/*
 * ============================================================
 *  PROBLEM: Contains Duplicate (LeetCode #217)
 *  Link: https://leetcode.com/problems/contains-duplicate/
 *  Difficulty: 🟢 Easy
 *  Pattern: EXISTENCE CHECK (HashSet)
 * ============================================================
 *
 *  STATEMENT:
 *  Given an integer array nums, return true if any value appears
 *  at least twice. Return false if every element is distinct.
 *
 *  Example:
 *  Input:  [1, 2, 3, 1]  → Output: true  (1 appears twice)
 *  Input:  [1, 2, 3, 4]  → Output: false
 *
 * ============================================================
 *  THINK BEFORE CODING:
 *
 *  Q: What am I checking?
 *  A: "Have I seen this number before?"
 *
 *  Q: Brute force?
 *  A: Compare every pair → O(n²)
 *
 *  Q: Better?
 *  A: As I scan, add to a SET. If it's already in the set → duplicate!
 * ============================================================
 */

#include <iostream>
#include <vector>
#include <unordered_set>
#include <algorithm>
using namespace std;

// ─────────────────────────────────────────────────────
// BRUTE FORCE — O(n²) time, O(1) space
// ─────────────────────────────────────────────────────
bool containsDuplicate_brute(vector<int>& nums) {
    for (int i = 0; i < nums.size(); i++) {
        for (int j = i + 1; j < nums.size(); j++) {
            if (nums[i] == nums[j]) return true;
        }
    }
    return false;
}

// ─────────────────────────────────────────────────────
// APPROACH 2 — O(n log n) time, O(1) space (Sorting)
// Sort first. Duplicates will be adjacent.
// ─────────────────────────────────────────────────────
bool containsDuplicate_sort(vector<int>& nums) {
    sort(nums.begin(), nums.end());
    for (int i = 1; i < nums.size(); i++) {
        if (nums[i] == nums[i - 1]) return true;
    }
    return false;
}

// ─────────────────────────────────────────────────────
// OPTIMAL — O(n) time, O(n) space (HashSet)
// ─────────────────────────────────────────────────────
bool containsDuplicate_optimal(vector<int>& nums) {
    unordered_set<int> seen;

    for (int num : nums) {
        if (seen.count(num)) return true;   // already seen!
        seen.insert(num);                    // remember it
    }
    return false;
}

/*
 * ─────────────────────────────────────────────────────
 *  DRY RUN: nums = [1, 2, 3, 1]
 *
 *  num=1: seen={}      → not found, insert → seen={1}
 *  num=2: seen={1}     → not found, insert → seen={1,2}
 *  num=3: seen={1,2}   → not found, insert → seen={1,2,3}
 *  num=1: seen={1,2,3} → FOUND! return true ✅
 *
 *  WHAT I LEARNED:
 *  → "Does X exist?" → HashSet (unordered_set)
 *  → HashSet = HashMap but without values, just keys
 *  → Use SET when you only care about existence, MAP when you need associated data
 * ─────────────────────────────────────────────────────
 */

int main() {
    vector<int> nums = {1, 2, 3, 1};
    cout << (containsDuplicate_optimal(nums) ? "true" : "false") << endl;
    return 0;
}
