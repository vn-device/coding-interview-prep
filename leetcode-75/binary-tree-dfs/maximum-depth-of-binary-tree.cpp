#include <algorithm>

struct TreeNode
{
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode* left, TreeNode* right) : val(x), left(left), right(right) {}
};

/*
 * Code Flow & Execution Pipeline: Maximum Depth of Binary Tree (LC 104 - Postorder DFS)
 *
 * 1. Base Case (`root == nullptr`):
 *    - Terminates recursion when descending past a leaf node (or when given an empty tree)
 *      and returns `0`, contributing zero depth from a null child pointer.
 *
 * 2. Postorder Subtree Aggregation (`1 + std::max(maxDepth(root->left), maxDepth(root->right))`):
 *    - Left Subtree Query: Calls `maxDepth(root->left)` to compute the longest root-to-leaf
 *      node count rooted at the left child.
 *    - Right Subtree Query: Calls `maxDepth(root->right)` to compute the longest root-to-leaf
 *      node count rooted at the right child.
 *    - Current Node Contribution: Takes the taller of the two subtrees via `std::max(...)`
 *      and adds `1` for `root` itself as the call stack unwinds.
 *
 * 3. Complexity:
 *    - Time Complexity: O(N) — visits every node in the tree exactly once.
 *    - Auxiliary Space: O(H) — proportional to tree height H due to the recursion call stack
 *      (O(log N) on a balanced tree; O(N) worst-case on a skewed chain).
 */
int maxDepth(TreeNode* root)
{
    if (root == nullptr)
    {
        return 0;
    }

    return 1 + std::max(maxDepth(root->left), maxDepth(root->right));
}