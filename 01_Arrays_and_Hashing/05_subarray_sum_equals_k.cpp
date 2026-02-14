/*
 * ============================================================
 *  PROBLEM: Subarray Sum Equals K (LeetCode #560)
 *  Link: https://leetcode.com/problems/subarray-sum-equals-k/
 *  Difficulty: 🟡 Medium
 *  Pattern: PREFIX SUM + HASHMAP (Combined!)
 * ============================================================
 *
 *  STATEMENT:
 *  Given an array of integers and an integer k,
 *  return the total number of subarrays whose sum equals k.
 *
 *  Example:
 *  Input:  nums = [1,1,1], k = 2
 *  Output: 2  (subarrays [1,1] at index 0-1 and 1-2)
 *
 *  Input:  nums = [1,2,3], k = 3
 *  Output: 2  (subarrays [1,2] and [3])
 *
 * ============================================================
 *  THINK BEFORE CODING:
 *
 *  Q: Brute force?
 *  A: Try every subarray (every start, every end) → O(n²)
 *
 *  Q: What's a subarray sum really?
 *  A: sum(i..j) = prefix[j] - prefix[i-1]
 *     So if prefix[j] - prefix[i-1] = k
 *     Then prefix[i-1] = prefix[j] - k
 *
 *  Q: Wait... "have I seen prefix[j] - k before"?
 *  A: That's a LOOKUP problem! HashMap of prefix sums!
 *
 *  This problem COMBINES prefix sum + complement lookup.
 *  It's Two Sum but with prefix sums instead of array values.
 * ============================================================
 */

#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

// ─────────────────────────────────────────────────────
// BRUTE FORCE — O(n²) time, O(1) space
// ─────────────────────────────────────────────────────
int subarraySum_brute(vector<int>& nums, int k) {
    int count = 0;
    for (int i = 0; i < nums.size(); i++) {
        int sum = 0;
        for (int j = i; j < nums.size(); j++) {
            sum += nums[j];
            if (sum == k) count++;
        }
    }
    return count;
}

// ─────────────────────────────────────────────────────
// OPTIMAL — O(n) time, O(n) space
// Prefix Sum + HashMap
// ─────────────────────────────────────────────────────
int subarraySum_optimal(vector<int>& nums, int k) {
    unordered_map<int, int> prefixCount;  // prefix_sum → how many times seen
    prefixCount[0] = 1;   // empty prefix (sum 0 seen once — the "before array starts")

    int sum = 0;     // running prefix sum
    int count = 0;

    for (int num : nums) {
        sum += num;                          // current prefix sum

        int complement = sum - k;            // what prefix sum do I need?

        if (prefixCount.count(complement)) {
            count += prefixCount[complement]; // found! add all occurrences
        }

        prefixCount[sum]++;                  // remember this prefix sum
    }

    return count;
}

/*
 * ─────────────────────────────────────────────────────
 *  DRY RUN: nums = [1, 2, 3], k = 3
 *
 *  Start: prefixCount = {0: 1}, sum = 0, count = 0
 *
 *  num=1: sum=1, need 1-3=-2, not in map → count=0
 *         store {0:1, 1:1}
 *
 *  num=2: sum=3, need 3-3=0, found! prefixCount[0]=1 → count=1
 *         store {0:1, 1:1, 3:1}
 *         (subarray [1,2] has sum 3 ✅)
 *
 *  num=3: sum=6, need 6-3=3, found! prefixCount[3]=1 → count=2
 *         store {0:1, 1:1, 3:1, 6:1}
 *         (subarray [3] has sum 3 ✅)
 *
 *  Answer: 2 ✅
 *
 *  WHY prefixCount[0] = 1?
 *  → When sum == k exactly (subarray from beginning), we need
 *    complement = sum - k = 0, and we should find it. The "0"
 *    represents the empty prefix before the array starts.
 *
 *  WHAT I LEARNED:
 *  → "Count subarrays with sum = k" → Prefix Sum + HashMap
 *  → It's literally Two Sum but on prefix sums!
 *  → Patterns COMBINE — this is why learning them separately matters
 *  → The prefixCount[0] = 1 initialization is crucial (easy to forget!)
 * ─────────────────────────────────────────────────────
 */

int main() {
    vector<int> nums1 = {1, 1, 1};
    cout << "Test 1: " << subarraySum_optimal(nums1, 2) << endl;  // 2

    vector<int> nums2 = {1, 2, 3};
    cout << "Test 2: " << subarraySum_optimal(nums2, 3) << endl;  // 2

    return 0;
}
