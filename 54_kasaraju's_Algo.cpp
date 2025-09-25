//{ Driver Code Starts
#include <bits/stdc++.h>
using namespace std;

// } Driver Code Ends

void dfs(int node, vector<int> &vis, vector<int> adj[], stack<int> &st)
{
    vis[node] = 1;
    for (auto it : adj[node])
    {
        if (vis[it] == 0)
        {
            dfs(it, vis, adj, st);
        }
    }

    st.push(node);
}

void dfs2(int node, vector<int> &vis, vector<int> adj[])
{
    vis[node] = 1;
    for (auto it : adj[node])
    {
        if (vis[it] == 0)
        {
            dfs2(it, vis, adj);
        }
    }
}

// Function to find number of strongly connected components in the graph.
int kosaraju(int V, vector<int> adj[])
{
    // code here
    vector<int> vis(V, 0);
    stack<int> st;
    // step 1 : store the edges according to finishing time.
    for (int i = 0; i < V; i++)
    {
        if (vis[i] == 0)
        {
            dfs(i, vis, adj, st);
        }
    }

    // step 2 : reverse the graph
    vector<int> adjT[V];
    for (int i = 0; i < V; i++)
    {
        vis[i] = 0;
        for (auto it : adj[i])
        {
            adjT[it].push_back(i);
        }
    }

    // step 3 : call dfs again

    int scc = 0;
    while (!st.empty())
    {
        int node = st.top();
        st.pop();

        if (vis[node] == 0)
        {
            scc++;
            dfs2(node, vis, adjT);
        }
    }

    return scc;
}
