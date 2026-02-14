/*
 * ============================================================
 *  PROBLEM: Two Sum (LeetCode #1)
 *  Link: https://leetcode.com/problems/two-sum/
 *  Difficulty: 🟢 Easy
 *  Pattern: LOOKUP / COMPLEMENT
 * ============================================================
 *
 *  STATEMENT:
 *  Given an array of integers nums and an integer target,
 *  return indices of the two numbers that add up to target.
 *  Each input has exactly one solution. Can't use same element twice.
 *
 *  Example:
 *  Input:  nums = [2, 7, 11, 15], target = 9
 *  Output: [0, 1]  (because 2 + 7 = 9)
 *
 * ============================================================
 *  THINK BEFORE CODING (spend 5 min here):
 *
 *  Q: What am I really looking for?
 *  A: For each num, I need (target - num) to exist somewhere else.
 *
 *  Q: Brute force?
 *  A: Check every pair → O(n²)
 *
 *  Q: Can I trade space for time?
 *  A: YES → As I scan, REMEMBER what I've seen. When I see a
 *     number, check if its complement was already seen.
 * ============================================================
 */

#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

// ─────────────────────────────────────────────────────
// BRUTE FORCE — O(n²) time, O(1) space
// Try every pair. Works but slow.
// ─────────────────────────────────────────────────────
vector<int> twoSum_brute(vector<int>& nums, int target) {
    int n = nums.size();
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (nums[i] + nums[j] == target) {
                return {i, j};
            }
        }
    }
    return {};
}

// ─────────────────────────────────────────────────────
// OPTIMAL — O(n) time, O(n) space
// HashMap: value → index. For each num, check complement.
// ─────────────────────────────────────────────────────
vector<int> twoSum_optimal(vector<int>& nums, int target) {
    unordered_map<int, int> seen;   // value → index

    for (int i = 0; i < nums.size(); i++) {
        int complement = target - nums[i];

        if (seen.count(complement)) {
            return {seen[complement], i};
        }

        seen[nums[i]] = i;   // remember for future elements
    }
    return {};
}

/*
 * ─────────────────────────────────────────────────────
 *  DRY RUN:
 *  nums = [2, 7, 11, 15], target = 9
 *
 *  i=0: num=2,  complement=7,  seen={}          → not found, store {2:0}
 *  i=1: num=7,  complement=2,  seen={2:0}       → FOUND 2! return [0, 1] ✅
 *
 *  WHY IT WORKS:
 *  - We only need to look BACKWARD (at what we've already seen)
 *  - HashMap gives O(1) lookup
 *  - One pass through array = O(n)
 *
 *  WHAT I LEARNED:
 *  → "Find pair that satisfies condition" → HashMap complement lookup
 *  → Trade O(n) space to remove one entire loop
 * ─────────────────────────────────────────────────────
 */

int main() {
    vector<int> nums = {2, 7, 11, 15};
    int target = 9;

    vector<int> result = twoSum_optimal(nums, target);
    cout << "Indices: [" << result[0] << ", " << result[1] << "]" << endl;

    return 0;
}
