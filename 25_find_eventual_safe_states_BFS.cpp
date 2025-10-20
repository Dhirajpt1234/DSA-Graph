class Solution {
public:
    vector<int> eventualSafeNodes(vector<vector<int>>& graph) {
        /*
        Time Complexity:
        - Build reverse graph O(V + E), Kahn's BFS O(V + E) → O(V + E)

        Space Complexity:
        - reverse graph + indegree + queue + result → O(V + E)
        */
        // Create a reversed graph
        int n = graph.size();
        
        vector<int> reversedGraph[n];
        for (int i = 0; i < n; i++) {
            for (auto neighbor : graph[i]) {
                reversedGraph[neighbor].push_back(i);
            }
        }
        
        // Calculate indegree for each node
        vector<int> indegree(n, 0);
        for (int i = 0; i < n; i++) {
            for (auto neighbor : reversedGraph[i]) {
                indegree[neighbor]++;
            }
        }
        
        // Find nodes with indegree 0
        queue<int> queue;
        for (int i = 0; i < n; i++) {
            if (indegree[i] == 0) {
                queue.push(i);
            }
        }
        
        vector<int> result;
        
        // BFS to find safe nodes
        while (!queue.empty()) {
            int currentNode = queue.front();
            queue.pop();
            
            result.push_back(currentNode);
            
            for (auto neighbor : reversedGraph[currentNode]) {
                indegree[neighbor]--;
                
                if (indegree[neighbor] == 0) {
                    queue.push(neighbor);
                }
            }
        }
        
        sort(result.begin(), result.end());
        return result;
    }
};