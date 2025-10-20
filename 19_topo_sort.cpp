#include <bits/stdc++.h>
using namespace std;

int main() {
    return 0;
}

/*
Time Complexity:
- DFS-based topological sort visits each vertex/edge once → O(V + E)

Space Complexity:
- visited array + recursion stack + output stack → O(V)
*/

class Solution {
private:
    void dfs(int node, vector<int>& visited, stack<int>& stack, vector<int> adj[]) {
        visited[node] = 1;
        for (auto neighbor : adj[node]) {
            if (!visited[neighbor]) {
                dfs(neighbor, visited, stack, adj);
            }
        }
        // Push node into the stack when it explores all the branches of it
        stack.push(node);
    }

public:
    // Function to return list containing vertices in Topological order
    vector<int> topoSort(int n, vector<int> adj[]) {
        vector<int> visited(n, 0);
        stack<int> stack;
        vector<int> result;

        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                dfs(i, visited, stack, adj);
            }
        }

        while (!stack.empty()) {
            result.push_back(stack.top());
            stack.pop();
        }

        return result;
    }
};
