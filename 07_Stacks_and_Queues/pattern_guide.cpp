/*
 * ============================================================
 *  STACKS & QUEUES — PATTERN GUIDE
 * ============================================================
 *
 *  STACK (LIFO — Last In First Out):
 *  Think: stack of plates. Last plate placed = first removed.
 *
 *  push(x)  → add to top       O(1)
 *  pop()    → remove from top   O(1)
 *  top()    → peek at top       O(1)
 *
 *  QUEUE (FIFO — First In First Out):
 *  Think: line at a store. First person in line = first served.
 *
 *  push(x)  → add to back      O(1)
 *  pop()    → remove from front  O(1)
 *  front()  → peek at front     O(1)
 *
 *  KEY PATTERNS:
 *  ───────────────────────────────────────────────────
 *  1. MATCHING/BALANCING (Stack)
 *     → "valid parentheses", "matching brackets"
 *     → Push openers, pop on closers, check match
 *
 *  2. MONOTONIC STACK
 *     → "next greater element", "largest rectangle"
 *     → Stack maintains increasing/decreasing order
 *     → This is the MOST asked stack pattern in interviews!
 *
 *  3. BFS uses QUEUE (covered in Graphs)
 *
 *  PRACTICE ORDER:
 *  01_valid_parentheses.cpp     → Matching              🟢 Easy
 *  02_min_stack.cpp             → Stack design           🟡 Medium
 *  03_daily_temperatures.cpp    → Monotonic stack        🟡 Medium
 * ============================================================
 */

#include <iostream>
#include <stack>
#include <queue>
#include <vector>
using namespace std;

// ─────────────────────────────────────────────────────
// C++ Stack & Queue Basics
// ─────────────────────────────────────────────────────
void demo() {
    // STACK
    stack<int> st;
    st.push(1); st.push(2); st.push(3);
    cout << "Stack top: " << st.top() << endl;   // 3 (LIFO)
    st.pop();
    cout << "After pop: " << st.top() << endl;   // 2

    // QUEUE
    queue<int> q;
    q.push(1); q.push(2); q.push(3);
    cout << "Queue front: " << q.front() << endl;  // 1 (FIFO)
    q.pop();
    cout << "After pop: " << q.front() << endl;    // 2
}

// ─────────────────────────────────────────────────────
// MONOTONIC STACK TEMPLATE
// "For each element, find the NEXT GREATER element"
// ─────────────────────────────────────────────────────
vector<int> nextGreaterElement(vector<int>& arr) {
    int n = arr.size();
    vector<int> result(n, -1);
    stack<int> st;   // stores INDICES

    for (int i = 0; i < n; i++) {
        // While current is greater than stack top → it's the answer for stack top
        while (!st.empty() && arr[i] > arr[st.top()]) {
            result[st.top()] = arr[i];
            st.pop();
        }
        st.push(i);
    }
    return result;
}

/*
 *  DRY RUN: [2, 1, 2, 4, 3]
 *
 *  i=0: push 0.            stack: [0(2)]
 *  i=1: 1 < 2, push 1.     stack: [0(2), 1(1)]
 *  i=2: 2 > 1, pop 1→ans=2. 2 == 2, push 2. stack: [0(2), 2(2)]
 *  i=3: 4 > 2, pop 2→ans=4. 4 > 2, pop 0→ans=4. push 3. stack: [3(4)]
 *  i=4: 3 < 4, push 4.     stack: [3(4), 4(3)]
 *
 *  Result: [4, 2, 4, -1, -1]
 *  → Next greater of 2 is 4, of 1 is 2, of 2 is 4, etc.
 *
 *  WHY O(n)?
 *  Each element is pushed and popped AT MOST once. 2n operations = O(n).
 */

int main() {
    demo();

    cout << "\n=== Next Greater Element ===" << endl;
    vector<int> arr = {2, 1, 2, 4, 3};
    auto result = nextGreaterElement(arr);
    for (int x : result) cout << x << " ";
    cout << endl;

    return 0;
}
