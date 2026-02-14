/*
 * ============================================================
 *  PROBLEM: Jump Game (LeetCode #55)
 *  Link: https://leetcode.com/problems/jump-game/
 *  Difficulty: 🟡 Medium
 *  Pattern: GREEDY — REACHABILITY
 * ============================================================
 *
 *  STATEMENT:
 *  Array where nums[i] = max jump length from position i.
 *  Can you reach the last index?
 *
 *  Example:
 *  [2,3,1,1,4] → true  (jump 1→2→3→4 or 1→3→4)
 *  [3,2,1,0,4] → false (stuck at index 3)
 *
 *  THINK:
 *  Track the FARTHEST position you can reach.
 *  If current position > farthest → stuck!
 * ============================================================
 */
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

bool canJump(vector<int>& nums) {
    int farthest = 0;

    for (int i = 0; i < nums.size(); i++) {
        if (i > farthest) return false;     // can't reach here!
        farthest = max(farthest, i + nums[i]);
    }
    return true;
}

/*
 *  DRY RUN: [2, 3, 1, 1, 4]
 *
 *  i=0: farthest = max(0, 0+2) = 2    (can reach index 2)
 *  i=1: farthest = max(2, 1+3) = 4    (can reach index 4!)
 *  i=2: farthest = max(4, 2+1) = 4
 *  i=3: farthest = max(4, 3+1) = 4
 *  i=4: reached end → true ✅
 *
 *  [3, 2, 1, 0, 4]
 *  i=0: farthest = 3
 *  i=1: farthest = 3
 *  i=2: farthest = 3
 *  i=3: farthest = 3
 *  i=4: 4 > 3 → false! Can't reach index 4 ❌
 *
 *  Time: O(n)   Space: O(1)
 *
 *  FOLLOW-UP: Jump Game II (#45) — minimum jumps (also greedy!)
 */

int main() {
    vector<int> nums1 = {2, 3, 1, 1, 4};
    vector<int> nums2 = {3, 2, 1, 0, 4};

    cout << (canJump(nums1) ? "true" : "false") << endl;  // true
    cout << (canJump(nums2) ? "true" : "false") << endl;  // false
    return 0;
}
