/*
 * ============================================================
 *  PROBLEM: Maximum Sum Subarray of Size K
 *  Difficulty: 🟢 Easy
 *  Pattern: FIXED SIZE SLIDING WINDOW
 * ============================================================
 *
 *  STATEMENT:
 *  Given an array and integer k, find the maximum sum of any
 *  contiguous subarray of size k.
 *
 *  Example:
 *  Input:  arr = [2, 1, 5, 1, 3, 2], k = 3
 *  Output: 9  (subarray [5, 1, 3])
 * ============================================================
 */

#include <iostream>
#include <vector>
#include <climits>
using namespace std;

// BRUTE: For each starting position, sum k elements → O(n*k)
int maxSum_brute(vector<int>& arr, int k) {
    int maxSum = INT_MIN;
    for (int i = 0; i <= (int)arr.size() - k; i++) {
        int sum = 0;
        for (int j = i; j < i + k; j++) {
            sum += arr[j];
        }
        maxSum = max(maxSum, sum);
    }
    return maxSum;
}

// OPTIMAL: Slide the window → O(n)
int maxSum_optimal(vector<int>& arr, int k) {
    int windowSum = 0;
    int maxSum = INT_MIN;

    for (int i = 0; i < arr.size(); i++) {
        windowSum += arr[i];          // add new element entering window

        if (i >= k - 1) {            // we have a full window
            maxSum = max(maxSum, windowSum);
            windowSum -= arr[i - k + 1];  // remove element leaving window
        }
    }
    return maxSum;
}

/*
 *  DRY RUN: [2, 1, 5, 1, 3, 2], k=3
 *
 *  i=0: sum=2                    (building window)
 *  i=1: sum=3                    (building window)
 *  i=2: sum=8,  max=8,  remove arr[0]=2 → sum=6     window [2,1,5]
 *  i=3: sum=7,  max=8,  remove arr[1]=1 → sum=6     window [1,5,1]
 *  i=4: sum=9,  max=9,  remove arr[2]=5 → sum=4     window [5,1,3] ✅
 *  i=5: sum=6,  max=9,  remove arr[3]=1 → sum=5     window [1,3,2]
 *
 *  Answer: 9 ✅
 */

int main() {
    vector<int> arr = {2, 1, 5, 1, 3, 2};
    cout << maxSum_optimal(arr, 3) << endl;
    return 0;
}
