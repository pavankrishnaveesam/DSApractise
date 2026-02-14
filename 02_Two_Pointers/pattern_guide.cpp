/*
 * ============================================================
 *  TWO POINTERS — PATTERN GUIDE
 * ============================================================
 *
 *  THE KEY INSIGHT:
 *  Instead of checking ALL pairs O(n²), use TWO pointers that
 *  move intelligently to eliminate impossible cases.
 *
 *  PRE-REQUISITE: Array is usually SORTED (or you sort it first)
 *
 *  2 SUB-PATTERNS:
 *  ───────────────────────────────────────────────────
 *
 *  1. OPPOSITE DIRECTION (squeeze from both ends)
 *
 *     L ────────────────────────→ ←──────────────── R
 *     [1, 2, 3, 4, 5, 6, 7, 8, 9]
 *
 *     → "pair sum", "palindrome", "container with most water"
 *     → L starts at 0, R starts at end
 *     → Move L right OR R left based on condition
 *
 *  2. SAME DIRECTION (fast & slow, or read & write)
 *
 *     S ──→
 *     F ──────────→
 *     [1, 1, 2, 2, 3, 3, 4]
 *
 *     → "remove duplicates in-place", "move zeros"
 *     → Slow pointer = write position
 *     → Fast pointer = read position
 *
 *  ───────────────────────────────────────────────────
 *  WHEN TO USE:
 *  → Array is sorted (or you can sort it)
 *  → "Find pair/triplet" with a condition
 *  → "In-place" modification without extra space
 *  → "Palindrome" checking
 *
 *  PRACTICE ORDER:
 *  01_two_sum_sorted.cpp        → Opposite direction   🟢 Easy
 *  02_valid_palindrome.cpp      → Opposite direction   🟢 Easy
 *  03_three_sum.cpp             → Two Pointers + loop  🟡 Medium
 *  04_container_with_most_water.cpp → Greedy squeeze   🟡 Medium
 *  05_remove_duplicates.cpp     → Same direction       🟢 Easy
 * ============================================================
 */

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// ─────────────────────────────────────────────────────
// TEMPLATE 1: OPPOSITE DIRECTION
// ─────────────────────────────────────────────────────
void opposite_direction_template(vector<int>& arr, int target) {
    // PRECONDITION: arr must be sorted!
    int left = 0;
    int right = arr.size() - 1;

    while (left < right) {
        int sum = arr[left] + arr[right];

        if (sum == target) {
            cout << "Found: " << arr[left] << " + " << arr[right] << endl;
            return;
        }
        else if (sum < target) {
            left++;      // need bigger sum → move left pointer right
        }
        else {
            right--;     // need smaller sum → move right pointer left
        }
    }
}
/*
 * WHY THIS WORKS (the key insight):
 *
 * Sorted: [1, 2, 4, 7, 11], target = 9
 *
 * L=1, R=11 → sum=12 > 9 → R must shrink (nothing with 11 will work)
 * L=1, R=7  → sum=8  < 9 → L must grow (nothing with 1 will work)
 * L=2, R=7  → sum=9  = 9 → FOUND ✅
 *
 * Each step ELIMINATES an entire row/column of possibilities.
 * That's why it's O(n) not O(n²).
 */


// ─────────────────────────────────────────────────────
// TEMPLATE 2: SAME DIRECTION (fast/slow or read/write)
// ─────────────────────────────────────────────────────
int same_direction_template(vector<int>& arr) {
    // Example: remove duplicates from sorted array
    if (arr.empty()) return 0;

    int write = 1;   // slow pointer (write position)

    for (int read = 1; read < arr.size(); read++) {   // fast pointer
        if (arr[read] != arr[read - 1]) {
            arr[write] = arr[read];
            write++;
        }
    }

    return write;   // new length
}

int main() {
    vector<int> arr1 = {1, 2, 4, 7, 11};
    cout << "=== Opposite Direction (target=9) ===" << endl;
    opposite_direction_template(arr1, 9);

    vector<int> arr2 = {1, 1, 2, 2, 3, 3, 4};
    cout << "\n=== Same Direction (remove dups) ===" << endl;
    int newLen = same_direction_template(arr2);
    cout << "New length: " << newLen << " → ";
    for (int i = 0; i < newLen; i++) cout << arr2[i] << " ";
    cout << endl;

    return 0;
}
