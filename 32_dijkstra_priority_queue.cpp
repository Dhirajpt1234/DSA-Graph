#include <bits/stdc++.h>
using namespace std;

/*
Time Complexity:
- Dijkstra with min-heap: O((V + E) log V)

Space Complexity:
- Distances + heap + adjacency → O(V + E)
*/

class Solution {
public:
    vector<int> dijkstra(int n, vector<vector<int>> adj[], int source) {
        // Priority queue to store {distance, node} pairs
        // Using greater<> to make it a min-heap
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        
        // Distance array initialized with infinity
        vector<int> distances(n, 1e8);
        
        // Distance to source is 0
        distances[source] = 0;
        pq.push({0, source});
        
        while (!pq.empty()) {
            int currentDistance = pq.top().first;
            int currentNode = pq.top().second;
            pq.pop();
            
            // Skip if we've already found a better path to this node
            if (currentDistance > distances[currentNode]) {
                continue;
            }
            
            // Explore all neighbors
            for (auto& edge : adj[currentNode]) {
                int neighborNode = edge[0];
                int edgeWeight = edge[1];
                
                // Calculate new distance
                int newDistance = currentDistance + edgeWeight;
                
                // If we found a shorter path, update it
                if (newDistance < distances[neighborNode]) {
                    distances[neighborNode] = newDistance;
                    pq.push({newDistance, neighborNode});
                }
            }
        }
        
        return distances;
    }
};

int main() {
    Solution solution;
    
    // Example usage
    int n = 5; // Number of nodes
    vector<vector<int>> adj[n];
    
    // Adding edges: {destination, weight}
    adj[0].push_back({1, 4});
    adj[0].push_back({2, 1});
    adj[1].push_back({3, 1});
    adj[2].push_back({1, 2});
    adj[2].push_back({3, 5});
    adj[3].push_back({4, 3});
    
    int source = 0;
    vector<int> distances = solution.dijkstra(n, adj, source);
    
    cout << "Shortest distances from node " << source << ":\n";
    for (int i = 0; i < n; i++) {
        if (distances[i] == 1e8) {
            cout << "Node " << i << ": Not reachable\n";
        } else {
            cout << "Node " << i << ": " << distances[i] << "\n";
        }
    }
    
    return 0;
}
