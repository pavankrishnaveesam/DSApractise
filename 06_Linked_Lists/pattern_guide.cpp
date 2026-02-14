/*
 * ============================================================
 *  LINKED LISTS — PATTERN GUIDE
 * ============================================================
 *
 *  WHAT IS IT:
 *  Nodes connected by pointers. No random access (unlike arrays).
 *
 *  Node: [data | next] → [data | next] → [data | NULL]
 *         head                              tail
 *
 *  WHY LEARN IT:
 *  → Tests pointer manipulation skills (interviews love this)
 *  → Foundation for Trees and Graphs (which are just linked structures)
 *
 *  THE 4 LINKED LIST PATTERNS:
 *  ───────────────────────────────────────────────────
 *  1. FAST & SLOW POINTERS (Runner technique)
 *     → Find middle, detect cycle, find cycle start
 *     → Slow moves 1 step, Fast moves 2 steps
 *
 *  2. REVERSAL
 *     → Reverse entire list or a portion
 *     → prev, curr, next — three pointer dance
 *
 *  3. DUMMY HEAD
 *     → Use a fake head node to simplify edge cases
 *     → Especially useful when head might change
 *
 *  4. MERGE
 *     → Merge two sorted lists (foundation for merge sort)
 *
 *  ───────────────────────────────────────────────────
 *  PRACTICE ORDER:
 *  01_reverse_linked_list.cpp     → Reversal pattern     🟢 Easy
 *  02_linked_list_cycle.cpp       → Fast & Slow          🟢 Easy
 *  03_merge_two_sorted_lists.cpp  → Merge + Dummy head   🟢 Easy
 *  04_middle_of_linked_list.cpp   → Fast & Slow          🟢 Easy
 *  05_reorder_list.cpp            → Combine patterns     🟡 Medium
 * ============================================================
 */

#include <iostream>
using namespace std;

// ─────────────────────────────────────────────────────
// NODE DEFINITION (used in all linked list problems)
// ─────────────────────────────────────────────────────
struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

// ─────────────────────────────────────────────────────
// TEMPLATE 1: REVERSE A LINKED LIST
// ─────────────────────────────────────────────────────
ListNode* reverseList(ListNode* head) {
    ListNode* prev = nullptr;
    ListNode* curr = head;

    while (curr != nullptr) {
        ListNode* next = curr->next;   // save next
        curr->next = prev;             // reverse the link
        prev = curr;                    // advance prev
        curr = next;                    // advance curr
    }
    return prev;   // new head
}
/*
 * PICTURE:
 * Before: 1 → 2 → 3 → NULL
 *
 * Step 1: NULL ← 1    2 → 3 → NULL
 *         prev  curr  next
 *
 * Step 2: NULL ← 1 ← 2    3 → NULL
 *               prev curr  next
 *
 * Step 3: NULL ← 1 ← 2 ← 3    NULL
 *                    prev curr  next
 *
 * After:  3 → 2 → 1 → NULL
 */

// ─────────────────────────────────────────────────────
// TEMPLATE 2: FAST & SLOW (find middle)
// ─────────────────────────────────────────────────────
ListNode* findMiddle(ListNode* head) {
    ListNode* slow = head;
    ListNode* fast = head;

    while (fast != nullptr && fast->next != nullptr) {
        slow = slow->next;        // 1 step
        fast = fast->next->next;  // 2 steps
    }
    return slow;   // when fast reaches end, slow is at middle!
}
/*
 * WHY IT WORKS:
 * Fast moves 2x speed. When fast finishes, slow is halfway.
 * Like two runners: one at 2x speed finishes when the slower one is at midpoint.
 */

// ─────────────────────────────────────────────────────
// TEMPLATE 3: DUMMY HEAD (simplifies edge cases)
// ─────────────────────────────────────────────────────
ListNode* mergeTwoLists(ListNode* l1, ListNode* l2) {
    ListNode dummy(0);         // fake head node
    ListNode* tail = &dummy;

    while (l1 && l2) {
        if (l1->val <= l2->val) {
            tail->next = l1;
            l1 = l1->next;
        } else {
            tail->next = l2;
            l2 = l2->next;
        }
        tail = tail->next;
    }
    tail->next = l1 ? l1 : l2;   // attach remaining

    return dummy.next;   // skip the dummy, return real head
}

// Helper: create list from array
ListNode* createList(vector<int>& arr) {
    ListNode dummy(0);
    ListNode* tail = &dummy;
    for (int x : arr) {
        tail->next = new ListNode(x);
        tail = tail->next;
    }
    return dummy.next;
}

// Helper: print list
void printList(ListNode* head) {
    while (head) {
        cout << head->val;
        if (head->next) cout << " → ";
        head = head->next;
    }
    cout << " → NULL" << endl;
}

int main() {
    vector<int> arr = {1, 2, 3, 4, 5};
    ListNode* head = createList(arr);

    cout << "Original: ";
    printList(head);

    cout << "Middle: " << findMiddle(head)->val << endl;

    head = reverseList(head);
    cout << "Reversed: ";
    printList(head);

    return 0;
}
