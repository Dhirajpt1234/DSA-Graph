#include <bits/stdc++.h>
using namespace std;

void bfs(int n, int m, vector<int> adj[])
{
    int vis[n + 1] = {0};
    queue<int> q;
    q.push(1);
    vis[1] = 1;

    while (!q.empty())
    {
        int cur = q.front();
        q.pop();

        cout << cur << " ";
        for (auto it : adj[cur])
        {
            if (!vis[it])
            {
                q.push(it);
                vis[it] = 1;
            }
        }
    }
}

int main()
{

    int n, m;
    cin >> n >> m;

    vector<int> adj[n + 1];

    // creation.
    for (int i = 0; i < m; i++)
    {
        int u, v;
        cin >> u >> v;

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    bfs(n, m, adj);

    return 0;
}