/*
 * ============================================================
 *  HEAPS / PRIORITY QUEUES — PATTERN GUIDE
 * ============================================================
 *
 *  WHAT IS A HEAP:
 *  A tree-based structure that gives you the MIN or MAX in O(1).
 *  Insert and remove are O(log n).
 *
 *  In C++: priority_queue
 *  ───────────────────────────────────────────────────
 *  priority_queue<int> maxHeap;                    // max at top (default)
 *  priority_queue<int, vector<int>, greater<int>> minHeap;  // min at top
 *
 *  maxHeap.push(5);      // insert
 *  maxHeap.top();        // peek max      O(1)
 *  maxHeap.pop();        // remove max    O(log n)
 *  maxHeap.size();       // count
 *  ───────────────────────────────────────────────────
 *
 *  KEY PATTERNS:
 *
 *  1. TOP-K ELEMENTS
 *     → "k largest", "k most frequent", "k closest"
 *     → Use a min-heap of size k: keeps k largest, top = k-th largest
 *
 *  2. MERGE K SORTED THINGS
 *     → "merge k sorted lists/arrays"
 *     → Min-heap of k elements, always pop smallest
 *
 *  3. STREAM MEDIAN
 *     → Two heaps: maxHeap for lower half, minHeap for upper half
 *
 *  ───────────────────────────────────────────────────
 *  WHEN TO USE:
 *  → "k largest/smallest"
 *  → "k most frequent"
 *  → Need to repeatedly get min/max efficiently
 *  → "merge k sorted" anything
 *
 *  PRACTICE ORDER:
 *  01_kth_largest.cpp          → Top-K             🟡 Medium
 *  02_top_k_frequent.cpp       → Frequency + Heap  🟡 Medium
 *  03_merge_k_sorted_lists.cpp → Merge pattern     🔴 Hard
 * ============================================================
 */

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

// ─────────────────────────────────────────────────────
// TOP-K TEMPLATE: Find k-th largest element
// ─────────────────────────────────────────────────────
int kthLargest(vector<int>& nums, int k) {
    // Min-heap of size k: top is the k-th largest
    priority_queue<int, vector<int>, greater<int>> minHeap;

    for (int num : nums) {
        minHeap.push(num);
        if (minHeap.size() > k) {
            minHeap.pop();    // remove smallest → keep only k largest
        }
    }
    return minHeap.top();    // smallest of the k largest = k-th largest
}

/*
 *  WHY MIN-HEAP for "k largest"?
 *
 *  nums = [3,2,1,5,6,4], k = 2
 *
 *  Process 3: heap = [3]
 *  Process 2: heap = [2, 3]
 *  Process 1: heap = [1, 2, 3] → size > 2, pop 1 → [2, 3]
 *  Process 5: heap = [2, 3, 5] → pop 2 → [3, 5]
 *  Process 6: heap = [3, 5, 6] → pop 3 → [5, 6]
 *  Process 4: heap = [4, 5, 6] → pop 4 → [5, 6]
 *
 *  Top = 5 = 2nd largest ✅
 *
 *  COUNTERINTUITIVE: To find k LARGEST, use MIN-heap.
 *  The min-heap "guards the door" — only the k largest survive.
 */

int main() {
    vector<int> nums = {3, 2, 1, 5, 6, 4};
    cout << "2nd largest: " << kthLargest(nums, 2) << endl;  // 5
    return 0;
}
