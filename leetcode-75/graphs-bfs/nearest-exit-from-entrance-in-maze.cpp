#include <vector>
#include <queue>

std::vector<int> m_RowDir = {-1, 1, 0, 0};
std::vector<int> m_ColDir = {0, 0, -1, 1};

bool isAtBorder(std::vector<std::vector<char>> &maze, int row, int col)
{
    if ((row == 0 || row == maze.size() - 1) ||
        (col == 0 || col == maze[0].size() - 1))
    {
        return true;
    }

    return false;
}

bool isValidStep(std::vector<std::vector<char>> &maze, int row, int col)
{
    int m = maze.size();
    int n = maze[0].size();

    if (row < 0 || row == m || col < 0 || col == n || maze[row][col] == '+')
    {
        return false;
    }

    return true;
}

int nearestExit(std::vector<std::vector<char>> &maze, std::vector<int> &entrance)
{
    std::queue<std::pair<int, int>> q;
    q.push({entrance[0], entrance[1]});

    int pathLen = 0;
    maze[entrance[0]][entrance[1]] = '+';

    while (!q.empty())
    {
        int size = q.size();

        while (size--)
        {
            int row = q.front().first;
            int col = q.front().second;
            q.pop();

            for (int i = 0; i < 4; ++i)
            {
                int newRow = row + m_RowDir[i];
                int newCol = col + m_ColDir[i];

                if (isValidStep(maze, newRow, newCol))
                {
                    maze[newRow][newCol] = '+';

                    if (isAtBorder(maze, newRow, newCol))
                    {
                        return pathLen + 1;
                    }
                    else
                    {
                        q.push({newRow, newCol});
                    }
                }
            }
        }

        ++pathLen;
    }

    return -1;
}