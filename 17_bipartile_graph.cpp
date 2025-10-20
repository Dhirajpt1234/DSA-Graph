//{ Driver Code Starts
#include <bits/stdc++.h>
using namespace std;

// } Driver Code Ends
/*
Time Complexity:
- BFS coloring over all vertices/edges → O(V + E)

Space Complexity:
- Color array + queue → O(V)
*/
class Solution {

  bool bpt(int node, vector<int> &color, vector<int> adj[]) {
    int n = color.size();
    queue<int> q;
    q.push(node);
    color[node] = 0;

    while (!q.empty()) {
      int node = q.front();
      q.pop();

      for (auto it : adj[node]) {
        if (color[it] == -1) {
          if (color[node] == 0)
            color[it] = 1;
          else
            color[it] = 0;

          q.push(it);
          
        } else {
          if (color[it] == color[node])
            return true;
        }
      }
    }

    return false;
  }

public:
  bool isBipartite(int n, vector<int> adj[]) {
    // Code here
    vector<int> color(n, -1);

    for (int i = 0; i < n; i++) {
      if (color[i] == -1) {
        if (bpt(i, color, adj))
          return false;
      }
    }

    return true;
  }
};
