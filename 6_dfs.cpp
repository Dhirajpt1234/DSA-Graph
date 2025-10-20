#include <bits/stdc++.h>
using namespace std;

/*
Time Complexity:
- DFS traversal visits each vertex and edge once → O(V + E)

Space Complexity:
- Visited array + recursion stack → O(V)
*/

void dfs(int node, int vis[], vector<int> adj[]) {
    vis[node] = 1;
    cout << node << " ";
    for (auto neighbor : adj[node]) {
        if (vis[neighbor] == 0) {
            vis[neighbor] = 1;
            dfs(neighbor, vis, adj);
        }
    }
}

int main() {
    int n, m;
    cin >> n >> m;

    vector<int> adj[n + 1];
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;

        adj[v].push_back(u);
        adj[u].push_back(v);
    }

    int vis[n + 1] = {0};
    dfs(2, vis, adj);

    return 0;
}

// Practice: https://www.geeksforgeeks.org/problems/depth-first-traversal-for-a-graph/1