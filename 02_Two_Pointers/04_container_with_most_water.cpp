/*
 * ============================================================
 *  PROBLEM: Container With Most Water (LeetCode #11)
 *  Link: https://leetcode.com/problems/container-with-most-water/
 *  Difficulty: 🟡 Medium
 *  Pattern: TWO POINTERS — GREEDY SQUEEZE
 * ============================================================
 *
 *  STATEMENT:
 *  Given n vertical lines (heights), find two lines that together
 *  with the x-axis form a container holding the most water.
 *
 *  Water = min(height[L], height[R]) * (R - L)
 *
 *  Example:
 *  Input:  [1,8,6,2,5,4,8,3,7]
 *  Output: 49  (lines at index 1 and 8: min(8,7) * 7 = 49)
 *
 * ============================================================
 *  THINK:
 *  Start with widest container (L=0, R=end).
 *  The SHORTER side limits water. So move the shorter side inward
 *  hoping to find a taller line.
 *  Moving the taller side can NEVER increase area (width shrinks,
 *  and the shorter side still limits height).
 * ============================================================
 */

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int maxArea(vector<int>& height) {
    int left = 0;
    int right = height.size() - 1;
    int maxWater = 0;

    while (left < right) {
        int width = right - left;
        int h = min(height[left], height[right]);
        maxWater = max(maxWater, width * h);

        // Move the SHORTER side (greedy choice)
        if (height[left] < height[right]) {
            left++;
        } else {
            right--;
        }
    }
    return maxWater;
}

/*
 *  DRY RUN: [1,8,6,2,5,4,8,3,7]
 *
 *  L=0(1), R=8(7): area=min(1,7)*8=8,   maxWater=8   → move L (1<7)
 *  L=1(8), R=8(7): area=min(8,7)*7=49,  maxWater=49  → move R (8>7)
 *  L=1(8), R=7(3): area=min(8,3)*6=18,  maxWater=49  → move R (8>3)
 *  L=1(8), R=6(8): area=min(8,8)*5=40,  maxWater=49  → move R (equal)
 *  ... continues, but 49 stays max
 *
 *  Answer: 49 ✅
 *  Time: O(n)   Space: O(1)
 *
 *  WHAT I LEARNED:
 *  → Not all two-pointer problems need sorted arrays
 *  → "Move the weaker side" is a greedy strategy
 *  → KEY: moving the taller side can NEVER help (prove to yourself!)
 */

int main() {
    vector<int> height = {1,8,6,2,5,4,8,3,7};
    cout << maxArea(height) << endl;   // 49
    return 0;
}
