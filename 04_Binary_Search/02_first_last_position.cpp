/*
 * ============================================================
 *  PROBLEM: Find First and Last Position (LeetCode #34)
 *  Link: https://leetcode.com/problems/find-first-and-last-position-of-element-in-sorted-array/
 *  Difficulty: 🟡 Medium
 *  Pattern: LOWER BOUND + UPPER BOUND
 * ============================================================
 *
 *  STATEMENT:
 *  Given sorted array with duplicates, find the first and last
 *  position of target. Return [-1,-1] if not found.
 *
 *  Example:
 *  Input:  [5,7,7,8,8,10], target = 8
 *  Output: [3, 4]
 * ============================================================
 */

#include <iostream>
#include <vector>
using namespace std;

// Find FIRST occurrence of target (leftmost)
int findFirst(vector<int>& nums, int target) {
    int left = 0, right = nums.size() - 1;
    int result = -1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (nums[mid] == target) {
            result = mid;        // found one, but keep going LEFT
            right = mid - 1;     // there might be earlier occurrence
        }
        else if (nums[mid] < target) left = mid + 1;
        else right = mid - 1;
    }
    return result;
}

// Find LAST occurrence of target (rightmost)
int findLast(vector<int>& nums, int target) {
    int left = 0, right = nums.size() - 1;
    int result = -1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (nums[mid] == target) {
            result = mid;        // found one, but keep going RIGHT
            left = mid + 1;      // there might be later occurrence
        }
        else if (nums[mid] < target) left = mid + 1;
        else right = mid - 1;
    }
    return result;
}

vector<int> searchRange(vector<int>& nums, int target) {
    return {findFirst(nums, target), findLast(nums, target)};
}

/*
 *  DRY RUN: [5,7,7,8,8,10], target = 8
 *
 *  findFirst:
 *  L=0,R=5: mid=2, val=7 < 8 → L=3
 *  L=3,R=5: mid=4, val=8 = 8 → result=4, R=3 (go left!)
 *  L=3,R=3: mid=3, val=8 = 8 → result=3, R=2 (go left!)
 *  L=3,R=2: done → return 3
 *
 *  findLast:
 *  L=0,R=5: mid=2, val=7 < 8 → L=3
 *  L=3,R=5: mid=4, val=8 = 8 → result=4, L=5 (go right!)
 *  L=5,R=5: mid=5, val=10 > 8 → R=4
 *  L=5,R=4: done → return 4
 *
 *  Answer: [3, 4] ✅
 *
 *  KEY INSIGHT:
 *  → When you find target, DON'T return immediately
 *  → Keep searching LEFT for first, RIGHT for last
 *  → This is the foundation for many advanced BS problems
 */

int main() {
    vector<int> nums = {5,7,7,8,8,10};
    auto result = searchRange(nums, 8);
    cout << "[" << result[0] << ", " << result[1] << "]" << endl;   // [3, 4]
    return 0;
}
