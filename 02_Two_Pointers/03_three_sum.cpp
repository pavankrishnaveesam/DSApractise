/*
 * ============================================================
 *  PROBLEM: 3Sum (LeetCode #15)
 *  Link: https://leetcode.com/problems/3sum/
 *  Difficulty: 🟡 Medium (VERY frequently asked!)
 *  Pattern: SORT + FIX ONE + TWO POINTERS
 * ============================================================
 *
 *  STATEMENT:
 *  Given array nums, find all unique triplets [a, b, c]
 *  such that a + b + c = 0.
 *
 *  Example:
 *  Input:  [-1, 0, 1, 2, -1, -4]
 *  Output: [[-1,-1,2], [-1,0,1]]
 *
 * ============================================================
 *  THINK BEFORE CODING:
 *
 *  Q: Brute force?
 *  A: Three nested loops → O(n³). Too slow.
 *
 *  Q: Can I reduce to Two Sum?
 *  A: YES! Fix one number, then find two numbers that sum to its negative.
 *     a + b + c = 0  →  b + c = -a  →  Two Sum with target = -a
 *
 *  Q: How to avoid duplicates?
 *  A: SORT first. Skip same values for the fixed number AND for pointers.
 * ============================================================
 */

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

vector<vector<int>> threeSum(vector<int>& nums) {
    vector<vector<int>> result;
    sort(nums.begin(), nums.end());    // STEP 1: Sort

    for (int i = 0; i < (int)nums.size() - 2; i++) {
        // Skip duplicates for the fixed number
        if (i > 0 && nums[i] == nums[i - 1]) continue;

        // Two pointers for the remaining two numbers
        int left = i + 1;
        int right = nums.size() - 1;
        int target = -nums[i];     // b + c must equal -a

        while (left < right) {
            int sum = nums[left] + nums[right];

            if (sum == target) {
                result.push_back({nums[i], nums[left], nums[right]});

                // Skip duplicates for both pointers
                while (left < right && nums[left] == nums[left + 1]) left++;
                while (left < right && nums[right] == nums[right - 1]) right--;

                left++;
                right--;
            }
            else if (sum < target) {
                left++;
            }
            else {
                right--;
            }
        }
    }
    return result;
}

/*
 *  DRY RUN: [-1, 0, 1, 2, -1, -4]
 *
 *  After sort: [-4, -1, -1, 0, 1, 2]
 *
 *  i=0, fix -4, target=4:
 *    L=1(-1), R=5(2): sum=1 < 4 → L++
 *    L=2(-1), R=5(2): sum=1 < 4 → L++
 *    L=3(0),  R=5(2): sum=2 < 4 → L++
 *    L=4(1),  R=5(2): sum=3 < 4 → L++
 *    L=5 >= R → done
 *
 *  i=1, fix -1, target=1:
 *    L=2(-1), R=5(2): sum=1 = 1 → found [-1,-1,2] ✅
 *    L=3(0),  R=4(1): sum=1 = 1 → found [-1,0,1] ✅
 *    L=4 >= R → done
 *
 *  i=2, fix -1, same as nums[1] → SKIP (avoid duplicate)
 *
 *  Result: [[-1,-1,2], [-1,0,1]] ✅
 *
 *  Time: O(n²)   Space: O(1) ignoring output
 *
 *  WHAT I LEARNED:
 *  → k-Sum problems: fix (k-2) numbers, use Two Pointers for last 2
 *  → Sort first to enable both Two Pointers AND duplicate skipping
 *  → The "skip duplicates" while-loops are a common interview trap
 */

int main() {
    vector<int> nums = {-1, 0, 1, 2, -1, -4};
    auto result = threeSum(nums);

    for (auto& triplet : result) {
        cout << "[" << triplet[0] << "," << triplet[1] << "," << triplet[2] << "]" << endl;
    }
    return 0;
}
