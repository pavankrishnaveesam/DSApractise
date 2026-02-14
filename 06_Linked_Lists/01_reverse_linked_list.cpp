/*
 * ============================================================
 *  PROBLEM: Reverse Linked List (LeetCode #206)
 *  Link: https://leetcode.com/problems/reverse-linked-list/
 *  Difficulty: 🟢 Easy (but CRITICAL — used everywhere)
 * ============================================================
 */
#include <iostream>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

// ITERATIVE — O(n) time, O(1) space
ListNode* reverseList(ListNode* head) {
    ListNode* prev = nullptr;
    ListNode* curr = head;

    while (curr) {
        ListNode* next = curr->next;
        curr->next = prev;
        prev = curr;
        curr = next;
    }
    return prev;
}

// RECURSIVE — O(n) time, O(n) space (call stack)
ListNode* reverseListRecursive(ListNode* head) {
    if (!head || !head->next) return head;   // base case

    ListNode* newHead = reverseListRecursive(head->next);  // reverse the rest
    head->next->next = head;   // make next node point back to me
    head->next = nullptr;      // I point to nothing now

    return newHead;
}
/*
 *  Recursive trace: 1 → 2 → 3 → NULL
 *
 *  reverseList(1): waits for reverseList(2)
 *    reverseList(2): waits for reverseList(3)
 *      reverseList(3): returns 3 (base case, only one node)
 *    back in reverseList(2): 3→next = 2, 2→next = NULL → 3 → 2
 *  back in reverseList(1): 2→next = 1, 1→next = NULL → 3 → 2 → 1
 *
 *  KNOW BOTH VERSIONS. Iterative for interviews, recursive to
 *  build your recursion muscle for Trees.
 */

int main() {
    // 1 → 2 → 3 → 4 → 5
    ListNode* head = new ListNode(1);
    head->next = new ListNode(2);
    head->next->next = new ListNode(3);
    head->next->next->next = new ListNode(4);
    head->next->next->next->next = new ListNode(5);

    head = reverseList(head);

    ListNode* curr = head;
    while (curr) {
        cout << curr->val << (curr->next ? " → " : " → NULL\n");
        curr = curr->next;
    }
    return 0;
}
