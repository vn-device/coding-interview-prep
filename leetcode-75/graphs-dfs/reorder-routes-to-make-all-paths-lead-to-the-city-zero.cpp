#include <vector>

int m_Count = 0;

void dfs(int node, int parent, std::vector<std::vector<std::pair<int, int>>> &v)
{
    for (auto &[neighbor, sign] : v[node])
    {
        if (neighbor != parent)
        {
            m_Count += sign;
            dfs(neighbor, node, v);
        }
    }
}

int minReorder(int n, std::vector<std::vector<int>> &connections)
{
    std::vector<std::vector<std::pair<int, int>>> adjacent(n);

    for (std::vector<int> &conn : connections)
    {
        adjacent[conn[0]].push_back({conn[1], 1});
        adjacent[conn[1]].push_back({conn[0], 0});
    }

    dfs(0, -1, adjacent);

    return m_Count;
}