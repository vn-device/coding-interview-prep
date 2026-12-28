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

void dfs(TreeNode *root, bool goLeft, int length, int &result)
{
    if (root == nullptr)
    {
        return;
    }

    result = std::max(result, length);

    if (goLeft)
    {
        dfs(root->left, false, length + 1, result);
        dfs(root->right, true, 1, result);
    }
    else
    {
        dfs(root->right, true, length + 1, result);
        dfs(root->left, false, 1, result);
    }
}

int longestZigZag(TreeNode *root)
{
    int result = 0;
    dfs(root, true, 0, result);
    dfs(root, false, 0, result);
    return result;
}