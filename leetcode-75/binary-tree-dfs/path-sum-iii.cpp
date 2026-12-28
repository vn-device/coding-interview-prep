#include <unordered_map>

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
 * Code Flow & Execution Pipeline: Path Sum III (LC 437 - Prefix Sum + Backtracking DFS)
 *
 * 1. Base Case (`root == nullptr`):
 *    - Terminates recursion when descending past a leaf node, leaving `currPrefix` and
 *      `prefixTable` untouched.
 *
 * 2. Root-to-Node Prefix Accumulation (`currPrefix += root->val`):
 *    - Extends the running ancestor sum down to `root` in 64-bit `long long` arithmetic
 *      to prevent signed 32-bit overflow on deep trees with large node values.
 *
 * 3. Target Subpath Lookup (`currPrefix - target`):
 *    - Checks how many ancestor prefixes along the current root-to-node path equal
 *      `currPrefix - target`; each match defines a valid downward subpath ending at `root`
 *      whose elements sum to `target`.
 *
 * 4. Record, Recurse, and Backtrack (`++prefixTable[currPrefix]` / `--prefixTable[currPrefix]`):
 *    - Registers `currPrefix` in `prefixTable` before visiting `root->left` and `root->right`
 *      so descendants can match against it.
 *    - Decrements `prefixTable[currPrefix]` upon exiting `root` (backtracking) so sibling
 *      subtrees never match prefix sums from an unrelated branch.
 *
 * 5. Complexity:
 *    - Time Complexity: O(N) — visits each of the N nodes once with O(1) average hash-map
 *      lookups and updates per node.
 *    - Auxiliary Space: O(H) — call-stack frames and active prefix entries are bounded by
 *      tree height H (O(log N) balanced; O(N) worst-case skewed).
 */
void findPath(
    TreeNode* root,
    int target,
    long long currPrefix,
    std::unordered_map<long long, int>& prefixTable,
    int& paths)
{
    if (root == nullptr)
    {
        return;
    }

    currPrefix += root->val;

    auto it = prefixTable.find(currPrefix - target);
    if (it != prefixTable.end())
    {
        paths += it->second;
    }

    ++prefixTable[currPrefix];

    findPath(root->left, target, currPrefix, prefixTable, paths);
    findPath(root->right, target, currPrefix, prefixTable, paths);

    --prefixTable[currPrefix];
}

int pathSum(TreeNode* root, int targetSum)
{
    int paths = 0;
    std::unordered_map<long long, int> prefixTable;
    prefixTable[0] = 1;

    findPath(root, targetSum, 0, prefixTable, paths);
    return paths;
}