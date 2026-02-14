/*
 * ============================================================
 *  PROBLEM: Two Sum II - Sorted Array (LeetCode #167)
 *  Link: https://leetcode.com/problems/two-sum-ii-input-array-is-sorted/
 *  Difficulty: 🟢 Easy → 🟡 Medium thinking
 *  Pattern: TWO POINTERS — OPPOSITE DIRECTION
 * ============================================================
 *
 *  STATEMENT:
 *  Given a 1-indexed sorted array, find two numbers that add to target.
 *  Return their indices [index1, index2].
 *
 *  Example:
 *  Input:  numbers = [2,7,11,15], target = 9
 *  Output: [1,2]
 *
 *  KEY DIFFERENCE from Two Sum #1:
 *  - Array is SORTED → we can use two pointers instead of HashMap
 *  - Must use O(1) extra space
 * ============================================================
 */

#include <iostream>
#include <vector>
using namespace std;

vector<int> twoSum(vector<int>& numbers, int target) {
    int left = 0;
    int right = numbers.size() - 1;

    while (left < right) {
        int sum = numbers[left] + numbers[right];

        if (sum == target) {
            return {left + 1, right + 1};   // 1-indexed
        }
        else if (sum < target) {
            left++;     // need bigger → move left forward
        }
        else {
            right--;    // need smaller → move right backward
        }
    }
    return {};
}

/*
 *  DRY RUN: [2, 7, 11, 15], target = 9
 *
 *  L=0(2), R=3(15): sum=17 > 9 → R--
 *  L=0(2), R=2(11): sum=13 > 9 → R--
 *  L=0(2), R=1(7):  sum=9  = 9 → return [1,2] ✅
 *
 *  Time: O(n)   Space: O(1)
 *
 *  COMPARE:
 *  Two Sum #1 (unsorted) → HashMap O(n) time, O(n) space
 *  Two Sum #2 (sorted)   → Two Pointers O(n) time, O(1) space
 *  → Sorting unlocks better space efficiency!
 */

int main() {
    vector<int> nums = {2, 7, 11, 15};
    auto result = twoSum(nums, 9);
    cout << "[" << result[0] << ", " << result[1] << "]" << endl;
    return 0;
}
