
#include <bits/stdc++.h>
using namespace std;

/*
Time Complexity (Adjacency List + Min-Heap):
- Each edge can be pushed to heap → O(E log V)

Space Complexity:
- Visited array O(V), heap up to O(E) in worst-case → O(V + E)
*/

// Function to find sum of weights of edges of the Minimum Spanning Tree using Prim's algorithm
int spanningTree(int V, vector<vector<int>> adj[]) {
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> minHeap;
    vector<int> visited(V, 0);
    minHeap.push({0, 0}); // Start with node 0 and weight 0

    int totalWeight = 0;

    while (!minHeap.empty()) {
        int currentNode = minHeap.top().second;
        int currentWeight = minHeap.top().first;
        minHeap.pop();

        // If node is already visited, skip it
        if (visited[currentNode] == 1) {
            continue;
        }

        // Mark node as visited and add weight to total
        visited[currentNode] = 1;
        totalWeight += currentWeight;

        // Iterate over adjacent nodes and add them to heap if not visited
        for (auto& edge : adj[currentNode]) {
            int neighborNode = edge[0];
            int edgeWeight = edge[1];

            if (!visited[neighborNode]) {
                minHeap.push({edgeWeight, neighborNode});
            }
        }
    }

    return totalWeight;
}