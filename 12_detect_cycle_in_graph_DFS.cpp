//{ Driver Code Starts
#include <bits/stdc++.h>
using namespace std;

// } Driver Code Ends
/*
Time Complexity:
- DFS over all vertices/edges in worst case → O(V + E)

Space Complexity:
- Visited array + recursion stack → O(V)
*/
class Solution {
private:
    // Function to detect cycle in an undirected graph using DFS
    bool detectCycleDFS(int node, int parent, vector<int>& visited, vector<int> adj[]) {
        visited[node] = 1;
        
        for (auto neighbor : adj[node]) {
            if (visited[neighbor] == 0) {
                visited[neighbor] = 1;
                if (detectCycleDFS(neighbor, node, visited, adj)) {
                    return true;
                }
            } else if (neighbor != parent) {
                return true;
            }
        }
        
        return false;
    }
    
public:
    // Function to detect cycle in an undirected graph
    bool isCycle(int n, vector<int> adj[]) {
        vector<int> visited(n, 0);
        
        for (int i = 0; i < n; i++) {
            if (visited[i] == 0) {
                if (detectCycleDFS(i, -1, visited, adj)) {
                    return true;
                }
            }
        }
        return false;
    }
};

//{ Driver Code Starts.
int main() {
    int tc;
    cin >> tc;
    while (tc--) {
        int V, E;
        cin >> V >> E;
        vector<int> adj[V];
        for (int i = 0; i < E; i++) {
            int u, v;
            cin >> u >> v;
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        Solution obj;
        bool ans = obj.isCycle(V, adj);
        if (ans)
            cout << "1\n";
        else
            cout << "0\n";
    }
    return 0;
}
// } Driver Code Ends