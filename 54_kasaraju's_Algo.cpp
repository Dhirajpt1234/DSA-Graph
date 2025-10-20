//{ Driver Code Starts
#include <bits/stdc++.h>
using namespace std;

// } Driver Code Ends

/*
Time Complexity:
- dfs / dfs2 (across all calls in a run): O(V + E)
- kosaraju: O(V + E) for first DFS + O(V + E) to reverse + O(V + E) for second pass => O(V + E)

Space Complexity:
- visited vector, call stack (up to O(V)), temporary stack, and reversed graph storage: O(V + E)
*/

void dfs(int node, vector<int>& visited, vector<int> adj[], stack<int>& stack) {
    visited[node] = 1;
    for (auto neighbor : adj[node]) {
        if (visited[neighbor] == 0) {
            dfs(neighbor, visited, adj, stack);
        }
    }
    stack.push(node);
}

void dfs2(int node, vector<int>& visited, vector<int> adj[]) {
    visited[node] = 1;
    for (auto neighbor : adj[node]) {
        if (visited[neighbor] == 0) {
            dfs2(neighbor, visited, adj);
        }
    }
}

// Function to find number of strongly connected components in the graph using Kosaraju's algorithm
int kosaraju(int V, vector<int> adj[]) {
    vector<int> visited(V, 0);
    stack<int> stack;
    
    // Step 1: Store nodes according to finishing time
    for (int i = 0; i < V; i++) {
        if (visited[i] == 0) {
            dfs(i, visited, adj, stack);
        }
    }

    // Step 2: Reverse the graph
    vector<int> reversedAdj[V];
    for (int i = 0; i < V; i++) {
        visited[i] = 0;
        for (auto neighbor : adj[i]) {
            reversedAdj[neighbor].push_back(i);
        }
    }

    // Step 3: Call DFS on reversed graph
    int stronglyConnectedComponents = 0;
    while (!stack.empty()) {
        int node = stack.top();
        stack.pop();

        if (visited[node] == 0) {
            stronglyConnectedComponents++;
            dfs2(node, visited, reversedAdj);
        }
    }

    return stronglyConnectedComponents;
}
