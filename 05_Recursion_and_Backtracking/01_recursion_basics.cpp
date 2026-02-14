/*
 * ============================================================
 *  RECURSION BASICS — Build Your Muscle
 *  Difficulty: 🟢 Easy
 * ============================================================
 *
 *  Before backtracking, you need to be COMFORTABLE with recursion.
 *  Solve these mentally before coding:
 *  → Can you see the base case?
 *  → Can you express the problem in terms of a smaller version?
 *
 *  KEY MINDSET: Don't trace every call. TRUST that the function
 *  works for smaller inputs and build from there.
 * ============================================================
 */

#include <iostream>
#include <vector>
#include <string>
using namespace std;

// ─────────────────────────────────────────────────────
// 1. Sum of array using recursion
// ─────────────────────────────────────────────────────
int sumArray(vector<int>& arr, int i) {
    if (i >= arr.size()) return 0;                // base: past end
    return arr[i] + sumArray(arr, i + 1);         // this + rest
}

// ─────────────────────────────────────────────────────
// 2. Reverse a string using recursion
// ─────────────────────────────────────────────────────
string reverseStr(string s) {
    if (s.length() <= 1) return s;                // base: 0 or 1 char
    return reverseStr(s.substr(1)) + s[0];        // reverse rest + first
}
// "hello" → reverse("ello") + "h" → reverse("llo") + "e" + "h" → ...

// ─────────────────────────────────────────────────────
// 3. Fibonacci (naive — we'll optimize with DP later!)
// ─────────────────────────────────────────────────────
int fib(int n) {
    if (n <= 1) return n;                          // base: fib(0)=0, fib(1)=1
    return fib(n - 1) + fib(n - 2);               // THIS IS O(2^n) — terrible!
}
// We'll fix this to O(n) in the DP section. That's the whole point of DP.

// ─────────────────────────────────────────────────────
// 4. Check if array is sorted (recursion thinking practice)
// ─────────────────────────────────────────────────────
bool isSorted(vector<int>& arr, int i) {
    if (i >= arr.size() - 1) return true;          // base: reached end
    if (arr[i] > arr[i + 1]) return false;         // not sorted!
    return isSorted(arr, i + 1);                    // check rest
}

// ─────────────────────────────────────────────────────
// 5. Print all numbers from n down to 1 (see the call stack)
// ─────────────────────────────────────────────────────
void countdown(int n) {
    if (n == 0) return;     // base case
    cout << n << " ";       // do something BEFORE recursive call
    countdown(n - 1);       // recurse
}

void countup(int n) {
    if (n == 0) return;     // base case
    countup(n - 1);         // recurse FIRST
    cout << n << " ";       // do something AFTER recursive call
}
// countdown(5): 5 4 3 2 1     (work before recursion)
// countup(5):   1 2 3 4 5     (work after recursion)
// SAME code, different order → different behavior!
// This is KEY for understanding tree traversals later.

/*
 *  THE CALL STACK — What happens in memory:
 *
 *  countdown(3):
 *  ┌─────────────┐
 *  │ countdown(3) │ → prints 3, calls countdown(2)
 *  │ countdown(2) │ → prints 2, calls countdown(1)
 *  │ countdown(1) │ → prints 1, calls countdown(0)
 *  │ countdown(0) │ → base case, returns
 *  └─────────────┘
 *  Output: 3 2 1
 *
 *  Each call is a "frame" on the stack. Stack space = O(n).
 *  This is why recursive solutions use O(depth) space.
 */

int main() {
    vector<int> arr = {3, 1, 4, 1, 5};

    cout << "Sum: " << sumArray(arr, 0) << endl;              // 14
    cout << "Reverse: " << reverseStr("hello") << endl;       // olleh
    cout << "Fib(10): " << fib(10) << endl;                   // 55
    cout << "Is sorted: " << isSorted(arr, 0) << endl;        // 0 (false)

    cout << "Countdown: "; countdown(5); cout << endl;
    cout << "Countup: ";   countup(5);   cout << endl;

    return 0;
}
