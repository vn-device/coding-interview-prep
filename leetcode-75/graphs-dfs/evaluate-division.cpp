#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>

void dfs(
    std::string node,
    std::string &dest,
    std::unordered_map<std::string, std::unordered_map<std::string, double>> &gr,
    std::unordered_set<std::string> &vis,
    double &ans,
    double temp)
{
    if (vis.find(node) != vis.end())
    {
        return;
    }

    vis.insert(node);

    if (node == dest)
    {
        ans = temp;
        return;
    }

    for (auto &ne : gr[node])
    {
        dfs(ne.first, dest, gr, vis, ans, temp * ne.second);
    }
}

void buildGraph(
    std::vector<std::vector<std::string>> &eq,
    std::vector<double> &val,
    std::unordered_map<std::string, std::unordered_map<std::string, double>> &gr)
{
    int eqs = eq.size();

    for (int i = 0; i < eqs; ++i)
    {
        gr[eq[i][0]][eq[i][1]] = val[i];
        gr[eq[i][1]][eq[i][0]] = 1.0 / val[i];
    }
}

std::vector<double> calcEquation(
    std::vector<std::vector<std::string>> &equations,
    std::vector<double> &values,
    std::vector<std::vector<std::string>> &queries)
{
    std::unordered_map<std::string, std::unordered_map<std::string, double>> graph;
    buildGraph(equations, values, graph);

    std::vector<double> result;

    for (std::vector<std::string> &query : queries)
    {
        if (graph.find(query[0]) == graph.end() || graph.find(query[1]) == graph.end())
        {
            result.push_back(-1.0);
        }
        else
        {
            std::unordered_set<std::string> visited;
            double ans = -1.0;
            double temp = 1.0;
            dfs(query[0], query[1], graph, visited, ans, temp);
            result.push_back(ans);
        }
    }

    return result;
}