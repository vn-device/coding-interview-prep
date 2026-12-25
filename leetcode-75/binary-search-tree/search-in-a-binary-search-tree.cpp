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
 * Code Flow & Execution Pipeline: Search in a Binary Search Tree (LC 700)
 *
 * 1. Cursor Initialization:
 *    - Sets a local traversal pointer `curr = root` so the input root pointer remains
 *      unmodified as the cursor descends the tree.
 *
 * 2. Iterative BST Search Loop (`while (curr != nullptr && curr->val != val)`):
 *    - Terminates immediately if the subtree is exhausted (`curr == nullptr`) or if the
 *      target value is located (`curr->val == val`).
 *    - Left Descent (`val < curr->val`): By the BST ordering invariant, `val` can only
 *      exist in the left subtree; advances `curr = curr->left`.
 *    - Right Descent (`val > curr->val`): Advances `curr = curr->right` to search the
 *      right subtree.
 *
 * 3. Return Value:
 *    - Returns `curr`, which points to the root of the matched subtree if `val` was found
 *      or `nullptr` if `val` does not exist in the tree.
 *
 * 4. Complexity:
 *    - Time Complexity: O(H) — traverses at most one node per level of tree height H
 *      (O(log N) on a balanced BST; O(N) worst-case on a skewed chain).
 *    - Auxiliary Space: O(1) — iterative pointer walk uses a single stack-allocated pointer
 *      with no recursion call-stack overhead.
 */
TreeNode* searchBST(TreeNode* root, int val)
{
    TreeNode* curr = root;

    while (curr != nullptr && curr->val != val)
    {
        if (val < curr->val)
        {
            curr = curr->left;
        }
        else
        {
            curr = curr->right;
        }
    }

    return curr;
}