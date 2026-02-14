/*
 * ============================================================
 *  PROBLEM: Koko Eating Bananas (LeetCode #875)
 *  Link: https://leetcode.com/problems/koko-eating-bananas/
 *  Difficulty: 🟡 Medium
 *  Pattern: BINARY SEARCH ON ANSWER
 * ============================================================
 *
 *  STATEMENT:
 *  Koko has piles of bananas. She eats at speed k (bananas/hour).
 *  She has h hours. Find the minimum k to finish all bananas.
 *
 *  Example:
 *  piles = [3,6,7,11], h = 8 → k = 4
 *
 * ============================================================
 *  THINK:
 *  We're not searching an array. We're searching for an ANSWER.
 *
 *  k can be from 1 to max(piles).
 *  For each k, we can check: "can she finish in h hours?"
 *  This check is MONOTONIC: if k works, k+1 also works.
 *
 *  [F, F, F, T, T, T, T, T]  → find first True!
 *    k=1      k=4
 * ============================================================
 */

#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
using namespace std;

// Can Koko finish all piles at speed k within h hours?
bool canFinish(vector<int>& piles, int k, int h) {
    long long hours = 0;
    for (int pile : piles) {
        hours += (pile + k - 1) / k;   // ceil(pile / k) using integer math
    }
    return hours <= h;
}

int minEatingSpeed(vector<int>& piles, int h) {
    int left = 1;                                        // minimum speed
    int right = *max_element(piles.begin(), piles.end()); // maximum speed

    while (left < right) {
        int mid = left + (right - left) / 2;

        if (canFinish(piles, mid, h)) {
            right = mid;       // mid works, try slower
        } else {
            left = mid + 1;    // mid too slow, try faster
        }
    }
    return left;
}

/*
 *  DRY RUN: piles = [3,6,7,11], h = 8
 *
 *  Search space: k from 1 to 11
 *
 *  L=1, R=11, mid=6: hours = 1+1+2+2 = 6 ≤ 8 → works! R=6
 *  L=1, R=6,  mid=3: hours = 1+2+3+4 = 10 > 8 → too slow! L=4
 *  L=4, R=6,  mid=5: hours = 1+2+2+3 = 8 ≤ 8 → works! R=5
 *  L=4, R=5,  mid=4: hours = 1+2+2+3 = 8 ≤ 8 → works! R=4
 *  L=4, R=4:  done → return 4 ✅
 *
 *  CEILING DIVISION TRICK:
 *  ceil(a/b) = (a + b - 1) / b   (integer math, no floating point!)
 *  Example: ceil(7/4) = (7+4-1)/4 = 10/4 = 2 ✅ (not 1!)
 *
 *  WHAT I LEARNED:
 *  → Binary search isn't just for arrays!
 *  → "Find minimum X that satisfies condition" → BS on answer
 *  → The canFinish() function is the "condition checker"
 *  → Search space = range of possible answers
 *
 *  THIS PATTERN APPEARS IN:
 *  → Split Array Largest Sum (#410)
 *  → Capacity to Ship Packages (#1011)
 *  → Magnetic Force Between Balls (#1552)
 */

int main() {
    vector<int> piles = {3, 6, 7, 11};
    cout << minEatingSpeed(piles, 8) << endl;    // 4
    return 0;
}
