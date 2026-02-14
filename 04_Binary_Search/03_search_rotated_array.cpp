/*
 * ============================================================
 *  PROBLEM: Search in Rotated Sorted Array (LeetCode #33)
 *  Link: https://leetcode.com/problems/search-in-rotated-sorted-array/
 *  Difficulty: 🟡 Medium (very frequently asked!)
 *  Pattern: MODIFIED BINARY SEARCH
 * ============================================================
 *
 *  STATEMENT:
 *  Sorted array rotated at some pivot. Find target in O(log n).
 *  [0,1,2,4,5,6,7] rotated → [4,5,6,7,0,1,2]
 *
 *  Example:
 *  Input:  nums = [4,5,6,7,0,1,2], target = 0
 *  Output: 4
 *
 * ============================================================
 *  THINK:
 *  Even though the array is rotated, at least ONE HALF is always sorted.
 *  Find which half is sorted, check if target is in that half.
 * ============================================================
 */

#include <iostream>
#include <vector>
using namespace std;

int search(vector<int>& nums, int target) {
    int left = 0, right = nums.size() - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (nums[mid] == target) return mid;

        // LEFT half is sorted
        if (nums[left] <= nums[mid]) {
            // Is target in the sorted left half?
            if (nums[left] <= target && target < nums[mid]) {
                right = mid - 1;   // yes, search left
            } else {
                left = mid + 1;    // no, search right
            }
        }
        // RIGHT half is sorted
        else {
            // Is target in the sorted right half?
            if (nums[mid] < target && target <= nums[right]) {
                left = mid + 1;    // yes, search right
            } else {
                right = mid - 1;   // no, search left
            }
        }
    }
    return -1;
}

/*
 *  DRY RUN: [4,5,6,7,0,1,2], target = 0
 *
 *  L=0(4), R=6(2), mid=3(7):
 *    Left half [4,5,6,7] is sorted (4<=7 ✅)
 *    Is 0 in [4,7)? No → search right. L=4
 *
 *  L=4(0), R=6(2), mid=5(1):
 *    Left half [0,1] is sorted (0<=1 ✅)
 *    Is 0 in [0,1)? Yes → search left. R=4
 *
 *  L=4(0), R=4(0), mid=4(0):
 *    Found! return 4 ✅
 *
 *  KEY INSIGHT:
 *  → One half is ALWAYS sorted in a rotated array
 *  → Check sorted half first (easier to reason about)
 *  → If target not in sorted half → must be in other half
 *
 *  Time: O(log n)   Space: O(1)
 */

int main() {
    vector<int> nums = {4,5,6,7,0,1,2};
    cout << search(nums, 0) << endl;    // 4
    cout << search(nums, 3) << endl;    // -1
    return 0;
}
