/*
 * ============================================================
 *  PROBLEM: Maximum Depth of Binary Tree (LeetCode #104)
 *  Link: https://leetcode.com/problems/maximum-depth-of-binary-tree/
 *  Difficulty: 🟢 Easy
 * ============================================================
 *
 *  The SIMPLEST tree recursion. If you get this, you get trees.
 *
 *  THINK:
 *  Depth of tree = 1 + max(depth of left subtree, depth of right subtree)
 *  Base case: empty tree → depth 0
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

int maxDepth(TreeNode* root) {
    if (!root) return 0;   // base case: empty tree

    int leftDepth = maxDepth(root->left);    // trust: gives left depth
    int rightDepth = maxDepth(root->right);  // trust: gives right depth

    return 1 + max(leftDepth, rightDepth);   // this node + deeper child
}

/*
 *       3
 *      / \
 *     9   20
 *        /  \
 *       15   7
 *
 *  maxDepth(3):
 *    maxDepth(9) = 1 + max(0, 0) = 1
 *    maxDepth(20):
 *      maxDepth(15) = 1
 *      maxDepth(7) = 1
 *      = 1 + max(1, 1) = 2
 *    = 1 + max(1, 2) = 3 ✅
 *
 *  SEE THE PATTERN? This is the tree formula:
 *  1. Base case (null)
 *  2. Recurse left and right
 *  3. Combine results
 */

int main() {
    TreeNode* root = new TreeNode(3);
    root->left = new TreeNode(9);
    root->right = new TreeNode(20);
    root->right->left = new TreeNode(15);
    root->right->right = new TreeNode(7);

    cout << "Max depth: " << maxDepth(root) << endl;   // 3
    return 0;
}
