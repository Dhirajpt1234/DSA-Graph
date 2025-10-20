class Solution {
private:
    vector<int> getTopologicalSort(int n, vector<int> adj[]) {
        /*
        Time Complexity:
        - Kahn's algorithm over all vertices/edges → O(V + E)

        Space Complexity:
        - indegree array + queue + result → O(V)
        */
        vector<int> indegree(n, 0);
        
        // Calculate indegree for each node
        for (int i = 0; i < n; i++) {
            for (auto neighbor : adj[i]) {
                indegree[neighbor]++;
            }
        }

        // Store all nodes with indegree 0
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

            for (auto neighbor : adj[currentNode]) {
                indegree[neighbor]--;

                if (indegree[neighbor] == 0) {
                    queue.push(neighbor);
                }
            }
        }

        return result;
    }

public:
    bool canFinish(int n, vector<vector<int>>& prerequisites) {
        vector<int> adj[n];

        // Prepare the graph from course prerequisites
        for (auto& prerequisite : prerequisites) {
            adj[prerequisite[1]].push_back(prerequisite[0]);
        }

        vector<int> topologicalOrder = getTopologicalSort(n, adj);

        return topologicalOrder.size() == n;
    }
};