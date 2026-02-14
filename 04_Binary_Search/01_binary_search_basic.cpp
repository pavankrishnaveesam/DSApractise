/*
 * ============================================================
 *  PROBLEM: Binary Search (LeetCode #704)
 *  Link: https://leetcode.com/problems/binary-search/
 *  Difficulty: 🟢 Easy
 *  Pattern: EXACT MATCH BINARY SEARCH
 * ============================================================
 *
 *  STATEMENT:
 *  Given sorted array and target, return index or -1.
 *
 *  THE FOUNDATION. Master this before anything else.
 * ============================================================
 */

#include <iostream>
#include <vector>
using namespace std;

int search(vector<int>& nums, int target) {
    int left = 0, right = nums.size() - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;   // prevents integer overflow

        if (nums[mid] == target) return mid;
        else if (nums[mid] < target) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

/*
 *  DRY RUN: [-1, 0, 3, 5, 9, 12], target = 9
 *
 *  left=0, right=5: mid=2, arr[2]=3  < 9 → left=3
 *  left=3, right=5: mid=4, arr[4]=9  = 9 → return 4 ✅
 *
 *  WHY mid = left + (right - left) / 2?
 *  → (left + right) / 2 can overflow if both are large
 *  → This is the safe version. Same math, no overflow.
 *
 *  Time: O(log n)   Space: O(1)
 */

int main() {
    vector<int> nums = {-1, 0, 3, 5, 9, 12};
    cout << search(nums, 9) << endl;    // 4
    cout << search(nums, 2) << endl;    // -1
    return 0;
}
