//{ Driver Code Starts
#include <bits/stdc++.h>
using namespace std;

// } Driver Code Ends

/*
Time Complexity:
- Building edge list O(E), sorting edges O(E log E), DSU unions/finds ~ O(E · α(V))
- Overall dominated by sorting: O(E log E)

Space Complexity:
- Edge list O(E) + DSU structures O(V) → O(V + E)
*/

class DisjointSet {
    vector<int> size, parent;

public:
    DisjointSet(int n) {
        size.resize(n + 1, 1);
        parent.resize(n + 1);
        for (int i = 0; i <= n; i++) {
            parent[i] = i;
        }
    }

    int findParent(int node) {
        if (node == parent[node]) {
            return node;
        }
        return parent[node] = findParent(parent[node]);
    }

    void unionBySize(int u, int v) {
        int parentU = findParent(u);
        int parentV = findParent(v);
        
        if (parentU == parentV) {
            return;
        }

        if (size[parentV] > size[parentU]) {
            parent[parentU] = parentV;
            size[parentV] += size[parentU];
        } else {
            parent[parentV] = parentU;
            size[parentU] += size[parentV];
        }
    }
};

class Solution {
public:
    // Function to find sum of weights of edges of the Minimum Spanning Tree using Kruskal's algorithm
    int spanningTree(int V, vector<vector<int>> adj[]) {
        vector<pair<int, pair<int, int>>> edges; // {weight, {u, v}}
        
        // Extract all edges from adjacency list
        for (int i = 0; i < V; i++) {
            for (auto& edge : adj[i]) {
                edges.push_back({edge[1], {edge[0], i}});
            }
        }

        // Sort edges by weight (very important for Kruskal's algorithm)
        sort(edges.begin(), edges.end());
        
        DisjointSet disjointSet(V);
        int totalWeight = 0;
        
        for (auto& edge : edges) {
            int weight = edge.first;
            int u = edge.second.first;
            int v = edge.second.second;

            // If nodes are in different components, add edge to MST
            if (disjointSet.findParent(u) != disjointSet.findParent(v)) {
                totalWeight += weight;
                disjointSet.unionBySize(u, v);
            }
        }

        return totalWeight;
    }
};

//{ Driver Code Starts.

int main()
{
    int t;
    cin >> t;
    while (t--)
    {
        int V, E;
        cin >> V >> E;
        vector<vector<int>> adj[V];
        int i = 0;
        while (i++ < E)
        {
            int u, v, w;
            cin >> u >> v >> w;
            vector<int> t1, t2;
            t1.push_back(v);
            t1.push_back(w);
            adj[u].push_back(t1);
            t2.push_back(u);
            t2.push_back(w);
            adj[v].push_back(t2);
        }

        Solution obj;
        cout << obj.spanningTree(V, adj) << "\n";
    }

    return 0;
}

// } Driver Code Ends