#include <queue>
#include <climits>

struct TreeNode
{
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode() : val(0), left(nullptr), right(nullptr) {}
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
    TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
};

int maxLevelSum(TreeNode *root)
{
    if (root == nullptr)
    {
        return 0;
    }

    std::queue<TreeNode *> q;
    q.push(root);

    int level = 1;
    int maxLevel = 1;
    int maxSum = INT_MIN;

    while (!q.empty())
    {
        int size = static_cast<int>(q.size());
        int levelSum = 0;

        for (int i = 0; i < size; ++i)
        {
            TreeNode *node = q.front();
            q.pop();

            levelSum += node->val;

            if (node->left != nullptr)
            {
                q.push(node->left);
            }
            if (node->right != nullptr)
            {
                q.push(node->right);
            }
        }

        if (levelSum > maxSum)
        {
            maxSum = levelSum;
            maxLevel = level;
        }

        ++level;
    }

    return maxLevel;
}