/*
 * ============================================================
 *  TREES — PATTERN GUIDE
 * ============================================================
 *
 *  🎯 YOU GAVE UP ON TREES BEFORE. Here's why it's different now:
 *  You now have RECURSION muscle from Floor 5. Trees ARE recursion.
 *  Every tree problem = "solve for root + recurse on children"
 *
 * ============================================================
 *  WHAT IS A TREE:
 *
 *           1          ← root
 *          / \
 *         2   3        ← children of 1
 *        / \   \
 *       4   5   6      ← leaves (no children)
 *
 *  - Each node has at most 2 children (binary tree)
 *  - No cycles (unlike graphs)
 *  - One root, every node reachable from root
 *
 * ============================================================
 *  THE 2 TRAVERSAL PATTERNS (everything builds on these)
 *
 *  1. DFS (Depth First Search) — go DEEP first
 *     Uses: recursion (or stack)
 *     3 flavors:
 *
 *     PREORDER:  Root → Left → Right   (process, then children)
 *     INORDER:   Left → Root → Right   (left child, process, right child)
 *     POSTORDER: Left → Right → Root   (children first, then process)
 *
 *     Remember countdown vs countup from recursion basics?
 *     SAME idea — where you do work relative to recursive calls.
 *
 *  2. BFS (Breadth First Search) — go WIDE first, level by level
 *     Uses: queue
 *
 *           1         Level 0
 *          / \
 *         2   3       Level 1
 *        / \   \
 *       4   5   6     Level 2
 *
 *     BFS visits: 1, 2, 3, 4, 5, 6
 *
 * ============================================================
 *  THE TREE PROBLEM FORMULA:
 *
 *  int solve(TreeNode* root) {
 *      if (root == NULL) return BASE_CASE;        // empty tree
 *
 *      int leftResult = solve(root->left);         // trust: works on left
 *      int rightResult = solve(root->right);       // trust: works on right
 *
 *      return COMBINE(root->val, leftResult, rightResult);
 *  }
 *
 *  That's it. EVERY tree problem follows this shape.
 *
 * ============================================================
 *  PRACTICE ORDER:
 *  01_max_depth.cpp            → Basic recursion         🟢 Easy
 *  02_invert_tree.cpp          → Recursion               🟢 Easy
 *  03_level_order_traversal.cpp→ BFS with queue          🟡 Medium
 *  04_validate_bst.cpp         → BST property + DFS      🟡 Medium
 *  05_lowest_common_ancestor.cpp → Classic DFS           🟡 Medium
 * ============================================================
 */

#include <iostream>
#include <vector>
#include <queue>
using namespace std;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

// ─────────────────────────────────────────────────────
// DFS TRAVERSALS
// ─────────────────────────────────────────────────────
void preorder(TreeNode* root) {
    if (!root) return;
    cout << root->val << " ";     // process ROOT
    preorder(root->left);          // then LEFT
    preorder(root->right);         // then RIGHT
}

void inorder(TreeNode* root) {
    if (!root) return;
    inorder(root->left);           // LEFT first
    cout << root->val << " ";     // then ROOT
    inorder(root->right);          // then RIGHT
}

void postorder(TreeNode* root) {
    if (!root) return;
    postorder(root->left);         // LEFT first
    postorder(root->right);        // then RIGHT
    cout << root->val << " ";     // ROOT last
}

// ─────────────────────────────────────────────────────
// BFS — Level Order Traversal
// ─────────────────────────────────────────────────────
vector<vector<int>> levelOrder(TreeNode* root) {
    vector<vector<int>> result;
    if (!root) return result;

    queue<TreeNode*> q;
    q.push(root);

    while (!q.empty()) {
        int levelSize = q.size();      // how many nodes at this level
        vector<int> level;

        for (int i = 0; i < levelSize; i++) {
            TreeNode* node = q.front(); q.pop();
            level.push_back(node->val);

            if (node->left)  q.push(node->left);    // add children for next level
            if (node->right) q.push(node->right);
        }
        result.push_back(level);
    }
    return result;
}

int main() {
    //       1
    //      / \
    //     2   3
    //    / \
    //   4   5
    TreeNode* root = new TreeNode(1);
    root->left = new TreeNode(2);
    root->right = new TreeNode(3);
    root->left->left = new TreeNode(4);
    root->left->right = new TreeNode(5);

    cout << "Preorder:  "; preorder(root);  cout << endl;  // 1 2 4 5 3
    cout << "Inorder:   "; inorder(root);   cout << endl;  // 4 2 5 1 3
    cout << "Postorder: "; postorder(root); cout << endl;  // 4 5 2 3 1

    cout << "BFS levels: " << endl;
    auto levels = levelOrder(root);
    for (auto& level : levels) {
        for (int x : level) cout << x << " ";
        cout << endl;
    }

    return 0;
}
