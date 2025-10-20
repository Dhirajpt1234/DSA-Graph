#include <bits/stdc++.h>
using namespace std;

/*
Time Complexity:
- DFS coloring over all vertices/edges → O(V + E)

Space Complexity:
- Color/visited arrays + recursion stack → O(V)
*/

int main()
{

    return 0;
}

class Solution
{
private:
    bool dfs(int node, int parent, vector<int> &color, vector<vector<int>> &graph)
    {
        for (auto it : graph[node])
        {
            if (color[it] == -1)
            {

                if (color[node] == 0)
                    color[it] = 1;
                else
                    color[it] = 0;

                if (dfs(it, node, color, graph))
                    return true;
            }
            else
            {
                if (parent != it)
                {
                    if (color[it] == color[node])
                        return true;
                }
            }
        }

        return false;
    }

public:
    bool isBipartite(vector<vector<int>> &graph)
    {
        int n = graph.size();
        vector<int> color(n, -1);
        for (int i = 0; i < n; i++)
        {
            if (color[i] == -1)
            {
                color[i] = 0;
                if (dfs(i, -1, color, graph))
                    return false;
            }
        }

        return true;
    }
};