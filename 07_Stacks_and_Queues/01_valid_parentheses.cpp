/*
 * ============================================================
 *  PROBLEM: Valid Parentheses (LeetCode #20)
 *  Link: https://leetcode.com/problems/valid-parentheses/
 *  Difficulty: 🟢 Easy
 *  Pattern: STACK — MATCHING
 * ============================================================
 */
#include <iostream>
#include <stack>
#include <string>
using namespace std;

bool isValid(string s) {
    stack<char> st;

    for (char c : s) {
        if (c == '(' || c == '{' || c == '[') {
            st.push(c);                        // push openers
        } else {
            if (st.empty()) return false;      // closer with no opener

            char top = st.top(); st.pop();
            if (c == ')' && top != '(') return false;
            if (c == '}' && top != '{') return false;
            if (c == ']' && top != '[') return false;
        }
    }
    return st.empty();   // all openers must be matched
}

/*
 *  DRY RUN: "{[()]}"
 *  '{' → push. stack: {
 *  '[' → push. stack: { [
 *  '(' → push. stack: { [ (
 *  ')' → pop (, match ✅. stack: { [
 *  ']' → pop [, match ✅. stack: {
 *  '}' → pop {, match ✅. stack: empty
 *  → return true ✅
 */

int main() {
    cout << isValid("()[]{}") << endl;    // 1 (true)
    cout << isValid("(]") << endl;        // 0 (false)
    cout << isValid("{[()]}") << endl;    // 1 (true)
    return 0;
}
