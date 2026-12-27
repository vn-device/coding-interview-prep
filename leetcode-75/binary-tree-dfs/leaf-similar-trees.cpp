#include <vector>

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
 * Code Flow & Execution Pipeline: Leaf-Similar Trees (LC 872 - Preorder DFS)
 *
 * 1. Null-Node Guard (`root == nullptr`):
 *    - Exits immediately when descending past a single-child internal node so null pointers
 *      are never dereferenced.
 *
 * 2. Leaf Identification (`root->left == nullptr && root->right == nullptr`):
 *    - Detects terminal leaf nodes and appends `root->val` to the output vector `v`, then
 *      returns early since no children exist below a leaf.
 *
 * 3. Left-to-Right Preorder Recursion (`findLeaves(root->left, v)` -> `findLeaves(root->right, v)`):
 *    - Recurses strictly down the left subtree before the right subtree, guaranteeing that
 *      leaf values are recorded in exact left-to-right order regardless of leaf depth.
 *
 * 4. Sequence Comparison (`seen1 == seen2`):
 *    - Populates `seen1` from `root1` and `seen2` from `root2`, then uses `std::vector::operator==`
 *      to verify identical leaf count and element-by-element equality.
 *
 * 5. Complexity:
 *    - Time Complexity: O(N1 + N2) — traverses every node in both trees once and compares
 *      the resulting leaf vectors in linear time.
 *    - Auxiliary Space: O(H1 + H2 + L1 + L2) — accounts for recursion stack depths H1, H2
 *      plus leaf storage vectors of lengths L1, L2 (O(N1 + N2) worst-case).
 */
void findLeaves(TreeNode* root, std::vector<int>& v)
{
    if (root == nullptr)
    {
        return;
    }

    if (root->left == nullptr && root->right == nullptr)
    {
        v.push_back(root->val);
        return;
    }

    findLeaves(root->left, v);
    findLeaves(root->right, v);
}

bool leafSimilar(TreeNode* root1, TreeNode* root2)
{
    std::vector<int> seen1;
    std::vector<int> seen2;

    findLeaves(root1, seen1);
    findLeaves(root2, seen2);

    return seen1 == seen2;
}