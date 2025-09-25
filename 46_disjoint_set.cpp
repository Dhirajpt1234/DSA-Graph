#include <bits/stdc++.h>
using namespace std;

class DisjointSet
{
    vector<int> rank, parent;

public:
    DisjointSet(int n)
    {
        rank.resize(n + 1, 0);
        parent.resize(n + 1);
        for (int i = 0; i <= n; i++)
        {
            parent[i] = i;
        }
    }

    int findUParent(int node)
    {
        if (node == parent[node])
            return node;
        return parent[node] = findUParent(parent[node]);
    }

    void unionByRank(int u, int v)
    {
        int up_u = parent[u];
        int up_v = parent[v];

        if (up_u == up_v)
            return;
        int rank_up_u = rank[up_u];
        int rank_up_v = rank[up_v];

        if (rank_up_u > rank_up_v)
        {
            parent[up_v] = up_u;
        }
        else if (rank_up_v > rank_up_u)
        {
            parent[up_u] = up_v;
        }
        else
        {
            rank[u]++;
            parent[up_v] = up_u;
        }
    }
};
int main()
{

    DisjointSet d(7);

    d.unionByRank(1, 2);
    d.unionByRank(3, 2);
    d.unionByRank(4, 5);
    d.unionByRank(6, 7);
    d.unionByRank(5, 6);

    if (d.findUParent(3) == d.findUParent(7))
        cout << "same";
    else
        cout << "Not same ";

    d.unionByRank(3, 7);

    if (d.findUParent(3) == d.findUParent(7))
        cout << "same";
    else
        cout << "Not same ";

    return 0;
}
