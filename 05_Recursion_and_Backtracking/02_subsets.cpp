/*
 * ============================================================
 *  PROBLEM: Subsets (LeetCode #78)
 *  Link: https://leetcode.com/problems/subsets/
 *  Difficulty: 🟡 Medium
 *  Pattern: BACKTRACKING — INCLUDE/EXCLUDE (Pick or Skip)
 * ============================================================
 *
 *  STATEMENT:
 *  Given an integer array of unique elements, return all possible subsets.
 *
 *  Example:
 *  Input:  [1, 2, 3]
 *  Output: [[], [1], [2], [3], [1,2], [1,3], [2,3], [1,2,3]]
 *
 * ============================================================
 *  THINK:
 *  For each element: INCLUDE it or SKIP it → 2 choices per element
 *  → 2^n total subsets (makes sense: 2³ = 8 subsets for [1,2,3])
 *
 *  Decision tree:
 *          []
 *       /      \
 *    [1]        []          ← include 1 or skip
 *   /   \      /   \
 * [1,2] [1]  [2]    []     ← include 2 or skip
 *  ...   ...  ...   ...    ← include 3 or skip
 * ============================================================
 */

#include <iostream>
#include <vector>
using namespace std;

void backtrack(vector<int>& nums, int start,
               vector<int>& current, vector<vector<int>>& result) {

    result.push_back(current);   // every state is a valid subset!

    for (int i = start; i < nums.size(); i++) {
        current.push_back(nums[i]);               // CHOOSE
        backtrack(nums, i + 1, current, result);   // EXPLORE (i+1, not i)
        current.pop_back();                        // UNCHOOSE
    }
}

vector<vector<int>> subsets(vector<int>& nums) {
    vector<vector<int>> result;
    vector<int> current;
    backtrack(nums, 0, current, result);
    return result;
}

/*
 *  DRY RUN: [1, 2, 3]
 *
 *  backtrack(start=0, curr=[])
 *    save []
 *    i=0: choose 1 → [1]
 *      backtrack(start=1, curr=[1])
 *        save [1]
 *        i=1: choose 2 → [1,2]
 *          backtrack(start=2, curr=[1,2])
 *            save [1,2]
 *            i=2: choose 3 → [1,2,3]
 *              backtrack(start=3, curr=[1,2,3])
 *                save [1,2,3]
 *              unchoose 3 → [1,2]
 *          unchoose 2 → [1]
 *        i=2: choose 3 → [1,3]
 *          backtrack(start=3, curr=[1,3])
 *            save [1,3]
 *          unchoose 3 → [1]
 *      unchoose 1 → []
 *    i=1: choose 2 → [2]
 *      ... save [2], [2,3]
 *    i=2: choose 3 → [3]
 *      ... save [3]
 *
 *  Result: [[], [1], [1,2], [1,2,3], [1,3], [2], [2,3], [3]] ✅
 *
 *  WHY i+1 not i?
 *  → Each element can be used ONCE. i+1 moves to next element.
 *  → If we used i again → elements could repeat (that's Combination Sum)
 *
 *  Time: O(2^n)   Space: O(n) for recursion depth
 */

int main() {
    vector<int> nums = {1, 2, 3};
    auto result = subsets(nums);

    for (auto& subset : result) {
        cout << "[";
        for (int i = 0; i < subset.size(); i++) {
            cout << subset[i] << (i < subset.size()-1 ? "," : "");
        }
        cout << "] ";
    }
    cout << endl;
    return 0;
}
