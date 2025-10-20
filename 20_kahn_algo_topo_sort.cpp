#include <bits/stdc++.h>
using namespace std;

/*
Time Complexity:
- Kahn's algorithm processes each vertex and edge once → O(V + E)

Space Complexity:
- indegree array + queue + result → O(V)
*/

// Function to return list containing vertices in Topological order using Kahn's algorithm
vector<int> topoSort(int V, vector<int> adj[]) {
    int n = V;
    vector<int> indegree(n, 0);
    
    // Calculate indegree for each node
    for (int i = 0; i < n; i++) {
        for (auto neighbor : adj[i]) {
            indegree[neighbor]++;
        }
    }

    // Find all nodes with indegree 0
    queue<int> queue;
    for (int i = 0; i < n; i++) {
        if (indegree[i] == 0) {
            queue.push(i);
        }
    }

    vector<int> result;
    while (!queue.empty()) {
        int currentNode = queue.front();
        queue.pop();

        result.push_back(currentNode);

        // Process all neighbors
        for (auto neighbor : adj[currentNode]) {
            indegree[neighbor]--;
            if (indegree[neighbor] == 0) {
                queue.push(neighbor);
            }
        }
    }

    return result;
}
