/*
 * ============================================================
 *  PROBLEM: Valid Palindrome (LeetCode #125)
 *  Link: https://leetcode.com/problems/valid-palindrome/
 *  Difficulty: 🟢 Easy
 *  Pattern: TWO POINTERS — OPPOSITE DIRECTION
 * ============================================================
 *
 *  STATEMENT:
 *  Given a string, determine if it's a palindrome considering
 *  only alphanumeric characters and ignoring case.
 *
 *  Example:
 *  "A man, a plan, a canal: Panama" → true
 *  "race a car" → false
 * ============================================================
 */

#include <iostream>
#include <string>
using namespace std;

bool isPalindrome(string s) {
    int left = 0;
    int right = s.length() - 1;

    while (left < right) {
        // Skip non-alphanumeric from left
        while (left < right && !isalnum(s[left])) left++;
        // Skip non-alphanumeric from right
        while (left < right && !isalnum(s[right])) right--;

        if (tolower(s[left]) != tolower(s[right])) {
            return false;
        }

        left++;
        right--;
    }
    return true;
}

/*
 *  DRY RUN: "A man, a plan, a canal: Panama"
 *
 *  L=A, R=a → match (case insensitive)
 *  L=m, R=m → match
 *  L=a, R=a → match
 *  L=n, R=n → match
 *  ... all match → true ✅
 *
 *  Time: O(n)   Space: O(1)
 *
 *  USEFUL C++ FUNCTIONS:
 *  isalnum(c)  → true if letter or digit
 *  isalpha(c)  → true if letter only
 *  isdigit(c)  → true if digit only
 *  tolower(c)  → lowercase version
 */

int main() {
    cout << (isPalindrome("A man, a plan, a canal: Panama") ? "true" : "false") << endl;
    cout << (isPalindrome("race a car") ? "true" : "false") << endl;
    return 0;
}
