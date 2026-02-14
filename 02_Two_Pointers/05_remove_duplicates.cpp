/*
 * ============================================================
 *  PROBLEM: Remove Duplicates from Sorted Array (LeetCode #26)
 *  Link: https://leetcode.com/problems/remove-duplicates-from-sorted-array/
 *  Difficulty: 🟢 Easy
 *  Pattern: TWO POINTERS — SAME DIRECTION (read/write)
 * ============================================================
 *
 *  STATEMENT:
 *  Given a sorted array, remove duplicates IN-PLACE.
 *  Return the new length. Modify the array so first k elements
 *  are unique values.
 *
 *  Example:
 *  Input:  [1,1,2]
 *  Output: 2, nums = [1,2,_]
 * ============================================================
 */

#include <iostream>
#include <vector>
using namespace std;

int removeDuplicates(vector<int>& nums) {
    if (nums.empty()) return 0;

    int write = 1;   // position to write next unique element

    for (int read = 1; read < nums.size(); read++) {
        if (nums[read] != nums[read - 1]) {     // new unique element!
            nums[write] = nums[read];
            write++;
        }
        // if duplicate → read moves forward, write stays (skip it)
    }

    return write;
}

/*
 *  DRY RUN: [0, 0, 1, 1, 1, 2, 2, 3, 3, 4]
 *
 *  write=1
 *  read=1: 0==0 → skip
 *  read=2: 1!=0 → nums[1]=1, write=2   → [0,1,1,1,1,2,2,3,3,4]
 *  read=3: 1==1 → skip
 *  read=4: 1==1 → skip
 *  read=5: 2!=1 → nums[2]=2, write=3   → [0,1,2,1,1,2,2,3,3,4]
 *  read=6: 2==2 → skip
 *  read=7: 3!=2 → nums[3]=3, write=4   → [0,1,2,3,1,2,2,3,3,4]
 *  read=8: 3==3 → skip
 *  read=9: 4!=3 → nums[4]=4, write=5   → [0,1,2,3,4,2,2,3,3,4]
 *
 *  Return 5. First 5 elements: [0,1,2,3,4] ✅
 *
 *  THE READ/WRITE MENTAL MODEL:
 *  ─────────────────────────────
 *  read  = "scanner" that looks at every element
 *  write = "builder" that only advances when something is worth keeping
 *
 *  This pattern appears in:
 *  → Remove element (#27)
 *  → Move zeroes (#283)
 *  → Remove duplicates from sorted list (#83)
 *
 *  Time: O(n)   Space: O(1)
 */

int main() {
    vector<int> nums = {0, 0, 1, 1, 1, 2, 2, 3, 3, 4};
    int k = removeDuplicates(nums);

    cout << "Length: " << k << endl;
    cout << "Array: ";
    for (int i = 0; i < k; i++) cout << nums[i] << " ";
    cout << endl;

    return 0;
}
