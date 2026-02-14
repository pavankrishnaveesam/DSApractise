/*
 * ============================================================
 *  SLIDING WINDOW — PATTERN GUIDE
 * ============================================================
 *
 *  THE KEY INSIGHT:
 *  Instead of recalculating from scratch for every subarray,
 *  SLIDE a window: add the new element, remove the old one.
 *
 *  PICTURE:
 *  ───────────────────────────────────────────────────
 *  Array: [2, 1, 5, 1, 3, 2]
 *
 *  Window of size 3:
 *  [2, 1, 5]             → sum = 8
 *     [1, 5, 1]          → sum = 8 - 2 + 1 = 7  (slide!)
 *        [5, 1, 3]       → sum = 7 - 1 + 3 = 9  (slide!)
 *           [1, 3, 2]    → sum = 9 - 5 + 2 = 6  (slide!)
 *
 *  Instead of summing 3 elements each time O(k), we do O(1) per slide!
 *  ───────────────────────────────────────────────────
 *
 *  2 SUB-PATTERNS:
 *
 *  1. FIXED SIZE WINDOW
 *     → Window size k is given
 *     → "max sum of subarray of size k"
 *     → Expand to size k, then slide (add right, remove left)
 *
 *  2. DYNAMIC/VARIABLE SIZE WINDOW
 *     → Window grows and shrinks based on a condition
 *     → "smallest subarray with sum >= target"
 *     → "longest substring without repeating characters"
 *     → Expand right, shrink left when condition violated
 *
 *  ───────────────────────────────────────────────────
 *  WHEN TO USE:
 *  → "subarray" or "substring" (contiguous!)
 *  → "maximum/minimum" of a contiguous portion
 *  → "of size k" or "with at most k"
 *  → "longest/shortest" substring with some property
 *
 *  PRACTICE ORDER:
 *  01_max_sum_subarray_k.cpp        → Fixed window        🟢 Easy
 *  02_longest_substring_no_repeat.cpp → Variable window   🟡 Medium
 *  03_min_window_substring.cpp      → Variable + HashMap  🔴 Hard
 * ============================================================
 */

#include <iostream>
#include <vector>
#include <unordered_map>
#include <string>
#include <climits>
using namespace std;

// ─────────────────────────────────────────────────────
// TEMPLATE 1: FIXED SIZE WINDOW
// ─────────────────────────────────────────────────────
int fixedWindowTemplate(vector<int>& arr, int k) {
    int windowSum = 0;
    int maxSum = INT_MIN;

    for (int i = 0; i < arr.size(); i++) {
        windowSum += arr[i];               // expand window (add right)

        if (i >= k - 1) {                  // window is full size
            maxSum = max(maxSum, windowSum);
            windowSum -= arr[i - k + 1];   // slide (remove left)
        }
    }
    return maxSum;
}

// ─────────────────────────────────────────────────────
// TEMPLATE 2: VARIABLE SIZE WINDOW
// ─────────────────────────────────────────────────────
int variableWindowTemplate(vector<int>& arr, int target) {
    int left = 0;
    int windowSum = 0;
    int minLen = INT_MAX;

    for (int right = 0; right < arr.size(); right++) {
        windowSum += arr[right];            // expand

        while (windowSum >= target) {       // condition met → try to shrink
            minLen = min(minLen, right - left + 1);
            windowSum -= arr[left];         // shrink from left
            left++;
        }
    }
    return minLen == INT_MAX ? 0 : minLen;
}

/*
 * VARIABLE WINDOW MENTAL MODEL:
 * ─────────────────────────────
 *  right pointer: always moves forward (expands)
 *  left pointer:  moves forward ONLY when condition is violated (shrinks)
 *
 *  Think of it as a caterpillar:
 *  - Front (right) stretches forward
 *  - Back (left) catches up when needed
 */

int main() {
    vector<int> arr = {2, 1, 5, 1, 3, 2};

    cout << "=== Fixed Window (k=3) ===" << endl;
    cout << "Max sum: " << fixedWindowTemplate(arr, 3) << endl;   // 9

    cout << "\n=== Variable Window (target>=7) ===" << endl;
    cout << "Min length: " << variableWindowTemplate(arr, 7) << endl;  // 2

    return 0;
}
