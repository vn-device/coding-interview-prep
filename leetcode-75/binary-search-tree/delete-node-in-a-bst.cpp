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
 * Code Flow & Execution Pipeline: Delete Node in a BST (LC 450 - Recursive)
 *
 * 1. Base Case (`root == nullptr`):
 *    - Terminates recursion when the search reaches an empty child pointer (meaning `key`
 *      does not exist in the BST) and returns `nullptr` so parent links remain intact.
 *
 * 2. BST Search & Subtree Re-attachment (`key < root->val` / `key > root->val`):
 *    - Exploits the BST ordering invariant to recurse strictly down either the left or right
 *      branch (`root->left = deleteNode(root->left, key)` or `root->right = deleteNode(...)`).
 *    - Assigning the recursive return value back to `root->left` or `root->right` automatically
 *      re-links the subtree if a child node is removed or replaced below.
 *
 * 3. Target Node Deletion (`key == root->val`):
 *    - Case 1 & 2 (0 or 1 Child):
 *      - If `root->left == nullptr`, frees `root` and returns `root->right` (which is `nullptr`
 *        for a leaf or the single right subtree) so the parent adopts it directly.
 *      - If `root->right == nullptr`, frees `root` and returns `root->left` symmetrically.
 *    - Case 3 (2 Children):
 *      - Locates the in-order successor (`succ`) by walking leftmost down `root->right`
 *        (`while (succ->left != nullptr)`), identifying the smallest key strictly greater than
 *        `root->val` (guaranteed to have at most one right child and no left child).
 *      - Overwrites `root->val = succ->val` to preserve BST ordering in-place without rewiring
 *        external pointers, then recursively invokes `root->right = deleteNode(root->right, succ->val)`
 *        to remove the duplicate successor node via Case 1 or Case 2.
 *
 * 4. Return & Complexity:
 *    - Returns `root` (the unchanged current node) on all non-deleted levels as the call stack unwinds.
 *    - Time Complexity: O(H) — traverses down one path of height H to locate `key` plus at most
 *      one path down the right subtree to find and delete the in-order successor (O(log N) balanced;
 *      O(N) worst-case skewed).
 *    - Auxiliary Space: O(H) — proportional to the maximum recursion call-stack depth.
 */
TreeNode* deleteNode(TreeNode* root, int key)
{
    if (root == nullptr)
    {
        return nullptr;
    }

    if (key < root->val)
    {
        root->left = deleteNode(root->left, key);
    }
    else if (key > root->val)
    {
        root->right = deleteNode(root->right, key);
    }
    else
    {
        // Case 1 & 2: 0 or 1 child
        if (root->left == nullptr)
        {
            TreeNode* rightChild = root->right;
            delete root;
            return rightChild;
        }

        if (root->right == nullptr)
        {
            TreeNode* leftChild = root->left;
            delete root;
            return leftChild;
        }

        // Case 3: 2 children — find in-order successor (min node in right subtree)
        TreeNode* succ = root->right;
        while (succ->left != nullptr)
        {
            succ = succ->left;
        }

        root->val = succ->val;
        root->right = deleteNode(root->right, succ->val);
    }

    return root;
}