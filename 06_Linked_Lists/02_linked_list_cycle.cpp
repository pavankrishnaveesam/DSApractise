/*
 * ============================================================
 *  PROBLEM: Linked List Cycle (LeetCode #141)
 *  Link: https://leetcode.com/problems/linked-list-cycle/
 *  Difficulty: 🟢 Easy
 *  Pattern: FAST & SLOW POINTERS
 * ============================================================
 *
 *  If there's a cycle, fast and slow WILL meet (like two runners
 *  on a circular track — the faster one laps the slower one).
 * ============================================================
 */
#include <iostream>
using namespace std;

struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

bool hasCycle(ListNode* head) {
    ListNode* slow = head;
    ListNode* fast = head;

    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;

        if (slow == fast) return true;   // they met → cycle!
    }
    return false;   // fast reached NULL → no cycle
}

/*
 *  WHY THEY MEET:
 *  Once both are in the cycle, the gap between them shrinks by 1
 *  each step (fast gains 1 step per iteration). So they MUST meet.
 *
 *  FOLLOW-UP: Find WHERE the cycle starts (LeetCode #142):
 *  After they meet, reset one pointer to head.
 *  Move both at speed 1. Where they meet again = cycle start.
 *  (Math proof: distance from head to cycle start = distance from
 *   meeting point to cycle start going around)
 */

int main() {
    ListNode* head = new ListNode(1);
    head->next = new ListNode(2);
    head->next->next = new ListNode(3);
    head->next->next->next = head->next;   // cycle: 3 → 2

    cout << (hasCycle(head) ? "Has cycle" : "No cycle") << endl;  // Has cycle
    return 0;
}
