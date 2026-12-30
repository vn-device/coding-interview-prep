#include <vector>

void dfs(std::vector<std::vector<int>> &rooms, int i, std::vector<bool> &v)
{
    v[i] = true;

    for (int j = 0; j < rooms[i].size(); ++j)
    {
        int key = rooms[i][j];

        if (!v[key])
        {
            dfs(rooms, key, v);
        }
    }
}

bool canVisitAllRooms(std::vector<std::vector<int>> &rooms)
{
    const int n = rooms.size();
    std::vector<bool> visited(n, false);

    dfs(rooms, 0, visited);

    for (int i = 0; i < n; ++i)
    {
        if (!visited[i])
        {
            return false;
        }
    }

    return true;
}