/*
 * ============================================================
 *  PROBLEM: Permutations (LeetCode #46)
 *  Link: https://leetcode.com/problems/permutations/
 *  Difficulty: 🟡 Medium
 *  Pattern: BACKTRACKING — CHOOSE/EXPLORE/UNCHOOSE
 * ============================================================
 *
 *  STATEMENT:
 *  Given array of distinct integers, return all permutations.
 *
 *  Example:
 *  Input:  [1, 2, 3]
 *  Output: [[1,2,3],[1,3,2],[2,1,3],[2,3,1],[3,1,2],[3,2,1]]
 *
 * ============================================================
 *  THINK:
 *  SUBSETS: each element is included or excluded (order doesn't matter)
 *  PERMUTATIONS: use ALL elements, ORDER matters
 *
 *  For each position, pick any unused element.
 *  → Need a "used" array to track what's already placed.
 * ============================================================
 */

#include <iostream>
#include <vector>
using namespace std;

void backtrack(vector<int>& nums, vector<int>& current,
               vector<bool>& used, vector<vector<int>>& result) {

    if (current.size() == nums.size()) {    // used all elements → save
        result.push_back(current);
        return;
    }

    for (int i = 0; i < nums.size(); i++) {
        if (used[i]) continue;              // skip already used elements

        used[i] = true;                     // CHOOSE
        current.push_back(nums[i]);

        backtrack(nums, current, used, result);   // EXPLORE

        current.pop_back();                 // UNCHOOSE
        used[i] = false;
    }
}

vector<vector<int>> permute(vector<int>& nums) {
    vector<vector<int>> result;
    vector<int> current;
    vector<bool> used(nums.size(), false);
    backtrack(nums, current, used, result);
    return result;
}

/*
 *  DRY RUN: [1, 2, 3]
 *
 *  Start: curr=[], used=[F,F,F]
 *    i=0: choose 1 → curr=[1], used=[T,F,F]
 *      i=0: skip (used)
 *      i=1: choose 2 → curr=[1,2], used=[T,T,F]
 *        i=0: skip, i=1: skip
 *        i=2: choose 3 → curr=[1,2,3] → SAVE ✅
 *        unchoose 3
 *      unchoose 2
 *      i=2: choose 3 → curr=[1,3], used=[T,F,T]
 *        i=1: choose 2 → curr=[1,3,2] → SAVE ✅
 *        unchoose 2
 *      unchoose 3
 *    unchoose 1
 *    i=1: choose 2 → ... → [2,1,3], [2,3,1]
 *    i=2: choose 3 → ... → [3,1,2], [3,2,1]
 *
 *  SUBSETS vs PERMUTATIONS — KEY DIFFERENCES:
 *  ─────────────────────────────────────────────
 *  Subsets:       loop from START to n (i+1 each level)
 *  Permutations:  loop from 0 to n (use 'used[]' array)
 *
 *  Subsets:       every node is a valid answer
 *  Permutations:  only LEAVES (full length) are valid
 *
 *  Subsets:       2^n results
 *  Permutations:  n! results
 *
 *  Time: O(n! * n)   Space: O(n)
 */

int main() {
    vector<int> nums = {1, 2, 3};
    auto result = permute(nums);

    for (auto& perm : result) {
        cout << "[";
        for (int i = 0; i < perm.size(); i++) {
            cout << perm[i] << (i < perm.size()-1 ? "," : "");
        }
        cout << "] ";
    }
    cout << endl;
    return 0;
}
