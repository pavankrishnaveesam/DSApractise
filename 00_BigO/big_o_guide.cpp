/*
 * ============================================================
 *  BIG-O COMPLEXITY — YOUR FOUNDATION
 * ============================================================
 *
 *  WHY? → You're not counting seconds.
 *  You're answering: "If input DOUBLES, how much SLOWER?"
 *
 *  THE ONLY 6 YOU NEED:
 *  ─────────────────────────────────────────────────────────
 *  O(1)        Constant       Same time always        ✅ Dream
 *  O(log n)    Logarithmic    +1 step when doubled    ✅ Amazing
 *  O(n)        Linear         2x slower               ✅ Good
 *  O(n log n)  Linearithmic   ~2.2x slower            ✅ Acceptable
 *  O(n²)       Quadratic      4x slower               ⚠️ Careful
 *  O(2ⁿ)       Exponential    Explodes                🔥 Avoid
 *
 *  CONSTRAINTS → EXPECTED COMPLEXITY (interview cheat):
 *  ─────────────────────────────────────────────────────────
 *  n ≤ 10        → O(n!) or O(2ⁿ)     (brute force OK)
 *  n ≤ 20        → O(2ⁿ)
 *  n ≤ 100       → O(n³)
 *  n ≤ 1,000     → O(n²)
 *  n ≤ 10⁵       → O(n log n) or O(n)
 *  n ≤ 10⁶       → O(n)
 *  n ≤ 10⁸       → O(log n) or O(1)
 * ============================================================
 */

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// ─────────────────────────────────────────────────────
// O(1) — CONSTANT: No loop, direct access
// ─────────────────────────────────────────────────────
void example_O1(vector<int>& arr) {
    int x = arr[0];     // doesn't matter if array has 10 or 10 million items
    int y = arr[arr.size() - 1];
    cout << x + y << endl;
}

// ─────────────────────────────────────────────────────
// O(log n) — LOGARITHMIC: Halving each step
// PATTERN: see /2 or *2 → think log n
// ─────────────────────────────────────────────────────
void example_Ologn(int n) {
    int count = 0;
    while (n > 0) {
        n = n / 2;   // halving → log n steps
        count++;
    }
    // n = 16 → 4 steps, n = 1024 → 10 steps, n = 1 million → 20 steps!
    cout << "Steps: " << count << endl;
}

// ─────────────────────────────────────────────────────
// O(n) — LINEAR: One pass through data
// ─────────────────────────────────────────────────────
int example_On(vector<int>& arr) {
    int sum = 0;
    for (int i = 0; i < arr.size(); i++) {
        sum += arr[i];   // visit each element once
    }
    return sum;
}

// ─────────────────────────────────────────────────────
// O(n log n) — LINEARITHMIC: Sorting lives here
// ─────────────────────────────────────────────────────
void example_Onlogn(vector<int>& arr) {
    sort(arr.begin(), arr.end());  // built-in sort = O(n log n)
}

// Also: a loop O(n) with halving inner loop O(log n)
void example_Onlogn_v2(int n) {
    for (int i = 0; i < n; i++) {           // O(n)
        for (int j = 1; j < n; j *= 2) {   // O(log n) ← multiplying!
            // total: O(n log n)
        }
    }
}

// ─────────────────────────────────────────────────────
// O(n²) — QUADRATIC: Nested loops both depending on n
// ─────────────────────────────────────────────────────
void example_On2(int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            // n * n = n²
        }
    }
}

// ─────────────────────────────────────────────────────
// O(2ⁿ) — EXPONENTIAL: Recursion branching into 2
// ─────────────────────────────────────────────────────
int example_O2n(int n) {
    if (n <= 1) return n;
    return example_O2n(n - 1) + example_O2n(n - 2);  // 2 calls each time
    // This is naive fibonacci — we'll fix it with DP later!
}


// ─────────────────────────────────────────────────────
// ⚡ THE 3 TRAPS THAT FOOL BEGINNERS
// ─────────────────────────────────────────────────────

// TRAP 1: Sequential loops ≠ nested loops
void trap1(int n) {
    for (int i = 0; i < n; i++) { }    // O(n)
    for (int j = 0; j < n; j++) { }    // O(n)
    // Total: O(n) + O(n) = O(2n) = O(n)  ← NOT n²!
    // RULE: Sequential = ADD. Nested = MULTIPLY.
}

// TRAP 2: += vs *=
void trap2(int n) {
    // This is O(n):
    for (int i = 0; i < n; i += 2) { }    // n/2 steps = still O(n)

    // This is O(log n):
    for (int i = 1; i < n; i *= 2) { }    // log(n) steps
    // += CRAWLS to n.  *= JUMPS to n.
}

// TRAP 3: Inner loop with constant bound
void trap3(int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < 5; j++) {    // always 5, doesn't grow with n
            // ...
        }
    }
    // O(5n) = O(n) ← NOT n²!
    // ASK: Does the inner loop grow with input? No → constant.
}


// ─────────────────────────────────────────────────────
// SPACE COMPLEXITY — Count the extra memory
// ─────────────────────────────────────────────────────
/*
 *  Few variables              → O(1)
 *  New array of size n        → O(n)
 *  2D matrix n×n              → O(n²)
 *  Recursive call stack depth → O(depth)
 *     → usually O(n) for linear recursion
 *     → O(log n) for binary search recursion
 */


int main() {
    cout << "=== Big-O Examples ===" << endl;

    vector<int> arr = {5, 2, 8, 1, 9, 3};

    cout << "O(1) example:" << endl;
    example_O1(arr);

    cout << "\nO(log n) example (n=1024):" << endl;
    example_Ologn(1024);

    cout << "\nO(n) sum: " << example_On(arr) << endl;

    cout << "\nO(2^n) fib(10): " << example_O2n(10) << endl;

    return 0;
}
