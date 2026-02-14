/*
 * ============================================================
 *  PROBLEM: Top K Frequent Elements (LeetCode #347)
 *  Link: https://leetcode.com/problems/top-k-frequent-elements/
 *  Difficulty: 🟡 Medium
 *  Pattern: FREQUENCY MAP + HEAP
 * ============================================================
 *
 *  Input:  nums = [1,1,1,2,2,3], k = 2
 *  Output: [1, 2]
 *
 *  APPROACH:
 *  1. Count frequencies (HashMap — from Floor 1!)
 *  2. Use min-heap of size k to keep k most frequent
 * ============================================================
 */
#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
using namespace std;

vector<int> topKFrequent(vector<int>& nums, int k) {
    // Step 1: Count frequencies
    unordered_map<int, int> freq;
    for (int num : nums) freq[num]++;

    // Step 2: Min-heap of size k (by frequency)
    // pair: {frequency, value}
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> minHeap;

    for (auto& [val, count] : freq) {
        minHeap.push({count, val});
        if (minHeap.size() > k) {
            minHeap.pop();   // remove least frequent
        }
    }

    // Step 3: Extract results
    vector<int> result;
    while (!minHeap.empty()) {
        result.push_back(minHeap.top().second);
        minHeap.pop();
    }
    return result;
}

/*
 *  PATTERNS COMBINING:
 *  → HashMap (from Floor 1) for frequency counting
 *  → Heap (Floor 9) for top-k selection
 *
 *  This is why learning patterns in ORDER matters!
 *
 *  Time: O(n log k)   Space: O(n)
 */

int main() {
    vector<int> nums = {1,1,1,2,2,3};
    auto result = topKFrequent(nums, 2);
    for (int x : result) cout << x << " ";   // 2 1 (or 1 2)
    cout << endl;
    return 0;
}
