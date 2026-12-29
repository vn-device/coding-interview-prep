#include <vector>

std::vector<std::vector<int>> m_Result;

void backtrack(int k, int target, int start, std::vector<int> &path)
{
    if (k == 0 && target == 0)
    {
        m_Result.push_back(path);
        return;
    }

    for (int i = start; i <= 9; ++i)
    {
        if (i > target || k <= 0)
        {
            break;
        }

        path.push_back(i);
        backtrack(k - 1, target - i, i + 1, path);
        path.pop_back();
    }
}

std::vector<std::vector<int>> combinationSum3(int k, int n)
{
    std::vector<int> path;
    backtrack(k, n, 1, path);
    return m_Result;
}