/*
 * ============================================================
 *  PROBLEM: Combination Sum (LeetCode #39)
 *  Link: https://leetcode.com/problems/combination-sum/
 *  Difficulty: 🟡 Medium
 *  Pattern: BACKTRACKING WITH REUSE
 * ============================================================
 *
 *  STATEMENT:
 *  Given array of distinct integers and a target, find all unique
 *  combinations that sum to target. Same number can be used unlimited times.
 *
 *  Example:
 *  Input:  candidates = [2,3,6,7], target = 7
 *  Output: [[2,2,3], [7]]
 *
 * ============================================================
 *  THINK:
 *  Like Subsets but:
 *  - We CAN reuse elements → pass i (not i+1)
 *  - We have a TARGET → prune when sum exceeds target
 * ============================================================
 */

#include <iostream>
#include <vector>
using namespace std;

void backtrack(vector<int>& candidates, int target, int start,
               vector<int>& current, vector<vector<int>>& result) {

    if (target == 0) {                  // found a valid combination!
        result.push_back(current);
        return;
    }
    if (target < 0) return;             // exceeded target, prune!

    for (int i = start; i < candidates.size(); i++) {
        current.push_back(candidates[i]);              // CHOOSE
        backtrack(candidates, target - candidates[i],
                  i, current, result);                  // EXPLORE (i, not i+1 → reuse!)
        current.pop_back();                             // UNCHOOSE
    }
}

vector<vector<int>> combinationSum(vector<int>& candidates, int target) {
    vector<vector<int>> result;
    vector<int> current;
    backtrack(candidates, target, 0, current, result);
    return result;
}

/*
 *  DRY RUN: candidates = [2,3,6,7], target = 7
 *
 *  backtrack(target=7, start=0, curr=[])
 *    i=0: choose 2, target=5 → [2]
 *      i=0: choose 2, target=3 → [2,2]
 *        i=0: choose 2, target=1 → [2,2,2]
 *          i=0: choose 2, target=-1 → PRUNE!
 *          i=1: choose 3, target=-2 → PRUNE!
 *        unchoose → [2,2]
 *        i=1: choose 3, target=0 → [2,2,3] → SAVE ✅
 *      unchoose → [2]
 *    ...
 *    i=3: choose 7, target=0 → [7] → SAVE ✅
 *
 *  SUBSETS vs COMBINATION SUM — THE DIFFERENCE:
 *  Subsets:          backtrack(i+1) → each element used once
 *  Combination Sum:  backtrack(i)   → can reuse elements
 *  
 *  Combination Sum II (#40): use i+1 AND skip duplicates
 *
 *  Time: O(n^(t/m)) where t=target, m=min candidate
 */

int main() {
    vector<int> candidates = {2, 3, 6, 7};
    auto result = combinationSum(candidates, 7);

    for (auto& combo : result) {
        cout << "[";
        for (int i = 0; i < combo.size(); i++) {
            cout << combo[i] << (i < combo.size()-1 ? "," : "");
        }
        cout << "] ";
    }
    cout << endl;
    return 0;
}
