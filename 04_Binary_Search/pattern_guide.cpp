/*
 * ============================================================
 *  BINARY SEARCH — PATTERN GUIDE
 * ============================================================
 *
 *  THE KEY INSIGHT:
 *  If you can ELIMINATE HALF the search space each step → O(log n)
 *
 *  IT'S NOT JUST FOR "FIND ELEMENT IN SORTED ARRAY"!
 *  Binary search works whenever:
 *  → There's a MONOTONIC condition (false false false TRUE TRUE TRUE)
 *  → You need to find the BOUNDARY between false and true
 *
 *  PICTURE:
 *  ───────────────────────────────────────────────────
 *  Search space:
 *  [F, F, F, F, T, T, T, T, T]
 *                ↑
 *         First True = Answer!
 *
 *  Binary search finds this boundary in O(log n)
 *  ───────────────────────────────────────────────────
 *
 *  3 TEMPLATES:
 *
 *  1. EXACT MATCH: "Find target in sorted array"
 *  2. LOWER BOUND: "First position where condition is true"
 *  3. SEARCH ON ANSWER: "What's the minimum/maximum X that works?"
 *     (the answer isn't in an array — you binary search the ANSWER itself)
 *
 *  ───────────────────────────────────────────────────
 *  WHEN TO USE:
 *  → "sorted array" (obvious)
 *  → "minimum/maximum that satisfies condition" (less obvious!)
 *  → n is huge (10^8+) and brute force is too slow
 *  → "find first/last occurrence"
 *
 *  PRACTICE ORDER:
 *  01_binary_search_basic.cpp   → Exact match          🟢 Easy
 *  02_first_last_position.cpp   → Lower/Upper bound    🟡 Medium
 *  03_search_rotated_array.cpp  → Modified BS           🟡 Medium
 *  04_koko_eating_bananas.cpp   → Search on answer      🟡 Medium
 * ============================================================
 */

#include <iostream>
#include <vector>
using namespace std;

// ─────────────────────────────────────────────────────
// TEMPLATE 1: EXACT MATCH
// ─────────────────────────────────────────────────────
int binarySearch(vector<int>& arr, int target) {
    int left = 0, right = arr.size() - 1;

    while (left <= right) {                  // NOTE: <= not <
        int mid = left + (right - left) / 2; // avoid overflow vs (l+r)/2

        if (arr[mid] == target) return mid;
        else if (arr[mid] < target) left = mid + 1;
        else right = mid - 1;
    }
    return -1;   // not found
}

// ─────────────────────────────────────────────────────
// TEMPLATE 2: LOWER BOUND (first position where arr[mid] >= target)
// ─────────────────────────────────────────────────────
int lowerBound(vector<int>& arr, int target) {
    int left = 0, right = arr.size();   // NOTE: right = size (not size-1)

    while (left < right) {              // NOTE: < not <=
        int mid = left + (right - left) / 2;

        if (arr[mid] >= target) {
            right = mid;       // mid could be the answer, keep it
        } else {
            left = mid + 1;    // mid is too small, exclude it
        }
    }
    return left;   // first position where arr[pos] >= target
}

// ─────────────────────────────────────────────────────
// TEMPLATE 3: SEARCH ON ANSWER
// "Can I achieve X?" → binary search over possible X values
// ─────────────────────────────────────────────────────
/*
 * bool canAchieve(int x) {
 *     // check if x is a feasible answer
 * }
 *
 * int searchOnAnswer(int low, int high) {
 *     while (low < high) {
 *         int mid = low + (high - low) / 2;
 *         if (canAchieve(mid)) {
 *             high = mid;        // mid works, try smaller
 *         } else {
 *             low = mid + 1;     // mid doesn't work, try bigger
 *         }
 *     }
 *     return low;
 * }
 */

int main() {
    vector<int> arr = {1, 3, 5, 7, 9, 11, 13};

    cout << "=== Exact Match ===" << endl;
    cout << "Find 7: index " << binarySearch(arr, 7) << endl;    // 3
    cout << "Find 6: index " << binarySearch(arr, 6) << endl;    // -1

    cout << "\n=== Lower Bound ===" << endl;
    cout << "First >= 6: index " << lowerBound(arr, 6) << endl;  // 3 (value 7)
    cout << "First >= 7: index " << lowerBound(arr, 7) << endl;  // 3 (value 7)

    return 0;
}
