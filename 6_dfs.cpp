#include <bits/stdc++.h>
using namespace std;

void dfs(int node, int vis[], vector<int> arr[])
{
    vis[node] = 1;
    cout << node << " ";
    for (auto it : arr[node])
    {
        if (vis[it] == 0)
        {
            vis[it] = 1;
            dfs(it, vis, arr);
        }
    }
}

int main()
{
    int n, m;
    cin >> n >> m;

    vector<int> adj[n + 1];
    for (int i = 0; i < m; i++)
    {
        int u, v;
        cin >> u >> v;

        adj[v].push_back(u);
        adj[u].push_back(v);
    }

    int vis[n + 1] = {0};
    dfs(2, vis, adj);

    return 0;
}