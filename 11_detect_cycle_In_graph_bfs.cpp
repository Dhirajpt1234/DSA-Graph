//{ Driver Code Starts
#include <bits/stdc++.h>
using namespace std;

// } Driver Code Ends
/*
Time Complexity:
- BFS over all vertices/edges in worst case → O(V + E)

Space Complexity:
- Visited array + queue → O(V)
*/
class Solution {
private:
    // Function to detect cycle in an undirected graph using BFS
    bool detectCycleBFS(int source, int visited[], vector<int> adj[]) {
        queue<pair<int, int>> queue;
        queue.push({source, -1});
        visited[source] = 1;

        while (!queue.empty()) {
            int currentNode = queue.front().first;
            int parentNode = queue.front().second;
            queue.pop();
            
            for (auto neighbor : adj[currentNode]) {
                if (visited[neighbor] == 0) {
                    visited[neighbor] = 1;
                    queue.push({neighbor, currentNode});
                } else {
                    if (neighbor != parentNode) {
                        return true;
                    }
                }
            }
        }
        return false;
    }

public:
    // Function to detect cycle in an undirected graph
    bool isCycle(int n, vector<int> adj[]) {
        int visited[n] = {0};
        
        for (int i = 0; i < n; i++) {
            if (visited[i] == 0) {
                if (detectCycleBFS(i, visited, adj)) {
                    return true;
                }
            }
        }
        return false;
    }
};

//{ Driver Code Starts.
int main()
{
    int tc;
    cin >> tc;
    while (tc--)
    {
        int V, E;
        cin >> V >> E;
        vector<int> adj[V];
        for (int i = 0; i < E; i++)
        {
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