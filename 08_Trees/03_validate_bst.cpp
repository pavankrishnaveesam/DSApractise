/*
 * ============================================================
 *  PROBLEM: Validate BST (LeetCode #98)
 *  Link: https://leetcode.com/problems/validate-binary-search-tree/
 *  Difficulty: 🟡 Medium
 *
 *  BST PROPERTY:
 *  For every node: ALL left subtree values < node < ALL right subtree values
 *
 *  TRICK: Pass valid range (min, max) down to each node.
 * ============================================================
 */
#include <iostream>
#include <climits>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

bool isValidBST(TreeNode* root, long minVal = LONG_MIN, long maxVal = LONG_MAX) {
    if (!root) return true;

    if (root->val <= minVal || root->val >= maxVal) return false;

    return isValidBST(root->left, minVal, root->val) &&    // left must be < root
           isValidBST(root->right, root->val, maxVal);     // right must be > root
}

/*
 *       5
 *      / \
 *     1   4       ← Is this a valid BST?
 *        / \
 *       3   6     ← 3 < 5? NO! 3 is in right subtree but less than 5.
 *
 *  isValidBST(5, -∞, +∞): val=5 ✅
 *    isValidBST(1, -∞, 5): val=1 ∈ (-∞,5) ✅
 *    isValidBST(4, 5, +∞): val=4 ∈ (5,+∞)? NO → return false ❌
 *
 *  COMMON MISTAKE: Only checking node > left and node < right
 *  is NOT enough. You need to check against the ENTIRE valid range.
 */

int main() {
    TreeNode* root = new TreeNode(5);
    root->left = new TreeNode(1);
    root->right = new TreeNode(4);
    root->right->left = new TreeNode(3);
    root->right->right = new TreeNode(6);

    cout << (isValidBST(root) ? "Valid" : "Invalid") << " BST" << endl;  // Invalid
    return 0;
}
