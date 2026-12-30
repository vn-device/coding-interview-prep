#include <vector>

void dfs(int node, std::vector<std::vector<int>> &isConnected, std::vector<bool> &v)
{
    v[node] = true;
    int len = isConnected.size();

    for (int i = 0; i < len; ++i)
    {
        if (isConnected[node][i] != 0 && !v[i])
        {
            dfs(i, isConnected, v);
        }
    }
}

int findCircleNum(std::vector<std::vector<int>> &isConnected)
{
    const int n = isConnected.size();
    int provinces = 0;
    std::vector<bool> visited(n, false);

    for (int i = 0; i < n; ++i)
    {
        if (!visited[i])
        {
            ++provinces;
            dfs(i, isConnected, visited);
        }
    }

    return provinces;
}