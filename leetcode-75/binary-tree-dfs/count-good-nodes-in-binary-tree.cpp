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
 * Code Flow & Execution Pipeline: Count Good Nodes in Binary Tree (LC 1448 - Top-Down DFS)
 *
 * 1. Base Case (`root == nullptr`):
 *    - Returns `0` immediately when descending past a leaf node so null children contribute
 *      zero good nodes.
 *
 * 2. Local Good-Node Evaluation (`root->val >= currMax`):
 *    - Compares `root->val` against `currMax` (the largest value seen along the ancestor
 *      path from the tree's root down to `root`'s parent).
 *    - Sets `good = 1` if no ancestor strictly exceeds `root->val`; otherwise `good = 0`.
 *
 * 3. Top-Down State Propagation (`currMax = std::max(currMax, root->val)`):
 *    - Updates `currMax` by value (local stack variable) so downward calls to `root->left`
 *      and `root->right` inherit the updated path maximum without mutating sibling branches.
 *
 * 4. Subtree Count Aggregation:
 *    - Accumulates `good += countGood(root->left, currMax)` and `good += countGood(root->right, currMax)`,
 *      returning the total count of good nodes in the subtree rooted at `root`.
 *
 * 5. Complexity:
 *    - Time Complexity: O(N) — visits each of the N nodes once in O(1) work per node.
 *    - Auxiliary Space: O(H) — call-stack depth proportional to tree height H (O(log N)
 *      balanced; O(N) worst-case skewed).
 */
int countGood(TreeNode* root, int currMax)
{
    if (root == nullptr)
    {
        return 0;
    }

    int good = 0;

    if (root->val >= currMax)
    {
        good = 1;
    }

    currMax = std::max(currMax, root->val);

    good += countGood(root->left, currMax);
    good += countGood(root->right, currMax);

    return good;
}

int goodNodes(TreeNode* root)
{
    return countGood(root, root->val);
}