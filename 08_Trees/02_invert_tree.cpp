/*
 * ============================================================
 *  PROBLEM: Invert Binary Tree (LeetCode #226)
 *  Link: https://leetcode.com/problems/invert-binary-tree/
 *  Difficulty: 🟢 Easy
 * ============================================================
 *
 *       4            4
 *      / \    →     / \
 *     2   7        7   2
 *    / \ / \      / \ / \
 *   1  3 6  9    9  6 3  1
 *
 *  THINK: Swap left and right children. Recurse on both.
 * ============================================================
 */
#include <iostream>
#include <algorithm>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

TreeNode* invertTree(TreeNode* root) {
    if (!root) return nullptr;

    // Swap children
    swap(root->left, root->right);

    // Recurse on both subtrees
    invertTree(root->left);
    invertTree(root->right);

    return root;
}

/*
 *  That's it. 4 lines of actual logic.
 *  Trees become simple when you trust recursion.
 *
 *  Time: O(n)   Space: O(h) where h = height (call stack)
 */

int main() {
    TreeNode* root = new TreeNode(4);
    root->left = new TreeNode(2);
    root->right = new TreeNode(7);
    root->left->left = new TreeNode(1);
    root->left->right = new TreeNode(3);

    invertTree(root);

    // Root should now have right=2, left=7
    cout << "Root: " << root->val << endl;         // 4
    cout << "Left: " << root->left->val << endl;   // 7
    cout << "Right: " << root->right->val << endl;  // 2
    return 0;
}
