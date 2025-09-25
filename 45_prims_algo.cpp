
#include <bits/stdc++.h>
using namespace std;

// Function to find sum of weights of edges of the Minimum Spanning Tree.
int spanningTree(int V, vector<vector<int>> adj[])
{
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    vector<int> vis(V, 0);
    pq.push({0, 0}); // initial set up is this.

    int sm = 0;

    while (!pq.empty())
    {
        int node = pq.top().second;
        int wt = pq.top().first;

        pq.pop();

        if (vis[node] == 1) // if any node is already taken , skip it , don't explore it.
            continue;

        vis[node] = 1; // if any node is not already taken ,take it. visit it.
        sm += wt;

        // iterate over its adajacents and push them into the pq if it is not visited yet.
        for (auto it : adj[node])
        {
            int adjNode = it[0];
            int adjWt = it[1];

            if (!vis[adjNode])
            {
                pq.push({adjWt, adjNode});
            }
        }
    }

    return sm;
}