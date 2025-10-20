class Solution {
public:
    // Function to find the shortest path from source to all other nodes
    /*
    Time Complexity:
    - BFS on unweighted graph visits each vertex/edge → O(V + E)

    Space Complexity:
    - Distance array + queue → O(V)
    */
    vector<int> shortestPath(vector<vector<int>>& adj, int src) {
        int n = adj.size();
        
        // Initialize distance array with infinity
        vector<int> dist(n, 1e9);
        queue<int> q;
        
        // Start BFS from source node
        q.push(src);
        dist[src] = 0;
        
        // BFS to find shortest distances
        while (!q.empty()) {
            int node = q.front();
            q.pop();
            
            // Check all neighbors
            for (auto it : adj[node]) {
                // If we found a shorter path to neighbor
                if (dist[node] + 1 < dist[it]) {
                    dist[it] = dist[node] + 1;
                    q.push(it);
                }
            }
        }
        
        // Convert unreachable nodes to -1
        for (int i = 0; i < n; i++) {
            if (dist[i] == 1e9) {
                dist[i] = -1;
            }
        }
        
        return dist;
    }
};