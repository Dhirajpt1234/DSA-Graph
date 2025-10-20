// User function Template for C++
/*
Time Complexity:
- Build adjacency + indegree: O(V + E)
- Topological sort: O(V + E)
- Relax edges in topo order: O(V + E)
- Overall: O(V + E)

Space Complexity:
- Adjacency list O(V + E) + indegree/dist/queue O(V) → O(V + E)
*/
class Solution {
private:
    void print(vector<pair<int, int>> adj[], int n) {
        for (int i = 0; i < n; i++) {
            cout << i << "---> ";
            for (auto pair : adj[i]) {
                cout << "{" << pair.first << " " << pair.second << "}";
            }
            cout << endl;
        }
    }

public:
    vector<int> shortestPath(int V, int E, vector<vector<int>>& edges) {
        // Build adjacency list
        vector<pair<int, int>> adj[V];  // node --> {node2, weight}
        for (int i = 0; i < edges.size(); i++) {
            adj[edges[i][0]].push_back({edges[i][1], edges[i][2]});
        }
        
        // print(adj, V); // Debug print
        
        // Calculate indegree for each node
        vector<int> indegree(V, 0);
        for (int i = 0; i < V; i++) {
            for (auto it : adj[i]) {
                indegree[it.first]++;
            }
        }
        
        // Find nodes with indegree 0
        queue<int> q;
        for (int i = 0; i < V; i++) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }
        
        // Perform topological sort
        vector<int> topoSorted;
        while (!q.empty()) {
            int node = q.front();
            q.pop();
            
            topoSorted.push_back(node);
            
            // Process neighbors
            for (auto it : adj[node]) {
                indegree[it.first]--;
                if (indegree[it.first] == 0) {
                    q.push(it.first);
                }
            }
        }
        
        // Initialize distance array
        vector<int> dist(V, 1e9);
        dist[0] = 0;  // Source node distance is 0
        
        // Process nodes in topological order
        for (int node : topoSorted) {
            if (dist[node] != 1e9) {  // Only process reachable nodes
                for (auto it : adj[node]) {
                    int nextNode = it.first;
                    int wt = it.second;
                    
                    if (dist[node] + wt < dist[nextNode]) {
                        dist[nextNode] = dist[node] + wt;
                    }
                }
            }
        }
        
        // Convert unreachable nodes to -1
        for (auto& it : dist) {
            if (it == 1e9) {
                it = -1;
            }
        }
        
        return dist;
    }
};
