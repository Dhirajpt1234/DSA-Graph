class Solution {
private:
    bool DFS_DAG(int node, int n, vector<int>& vis, vector<int>& path, 
                 vector<vector<int>>& graph, vector<int>& ans) {
        /*
        Time Complexity:
        - DFS across all vertices/edges → O(V + E)

        Space Complexity:
        - vis + path + recursion stack → O(V)
        */
        // Mark current node as visited and in current path
        vis[node] = 1;
        path[node] = 1;

        // Check all neighbors
        for (auto it : graph[node]) {
            if (vis[it] == 0) {
                // If neighbor not visited, recursively check
                if (!DFS_DAG(it, n, vis, path, graph, ans)) {
                    return false;
                }
            } else {
                // If neighbor is visited and in current path, cycle detected
                if (path[it] == 1) {
                    return false;
                }
            }
        }

        // Remove from current path
        path[node] = 0;
        
        // Add to safe nodes
        ans.push_back(node);
        return true;
    }

public:
    vector<int> eventualSafeNodes(vector<vector<int>>& graph) {
        int n = graph.size();
        vector<int> vis(n, 0);  // visited array
        vector<int> path(n, 0); // path array to detect cycles
        vector<int> ans;        // result array

        // Check all nodes
        for (int i = 0; i < n; i++) {
            if (vis[i] == 0) {
                DFS_DAG(i, n, vis, path, graph, ans);
            }
        }

        // Sort the result
        sort(ans.begin(), ans.end());
        return ans;
    }
};