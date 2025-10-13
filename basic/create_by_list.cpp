#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    vector<int> adjacencyList[n + 1];
    
    // Create adjacency list
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;

        adjacencyList[u].push_back(v);
        adjacencyList[v].push_back(u);
    }

    // Print adjacency list
    for (int i = 1; i < n + 1; i++) {
        for (int j = 0; j < adjacencyList[i].size(); j++) {
            cout << adjacencyList[i][j] << " ";
        }
        cout << endl;
    }

    return 0;
}