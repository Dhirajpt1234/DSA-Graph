#include <bits/stdc++.h>
using namespace std;

/*
Time Complexity:
- BFS traversal visits each vertex and edge once → O(V + E)

Space Complexity:
- Visited array + queue → O(V)
*/

void bfs(int n, int m, vector<int> adj[]) {
    int vis[n + 1] = {0};
    queue<int> q;
    q.push(1);
    vis[1] = 1;

    while (!q.empty()) {
        int currentNode = q.front();
        q.pop();

        cout << currentNode << " ";
        for (auto neighbor : adj[currentNode]) {
            if (!vis[neighbor]) {
                q.push(neighbor);
                vis[neighbor] = 1;
            }
        }
    }
}

int main() {
    int n, m;
    cin >> n >> m;

    vector<int> adj[n + 1];

    // Create adjacency list
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;

        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    bfs(n, m, adj);

    return 0;
}

// Practice link: https://www.geeksforgeeks.org/problems/bfs-traversal-of-graph/1