#include <bits/stdc++.h>
using namespace std;

class DisjointSet
{
    vector<int> parent, size;

public:
    DisjointSet(int n)
    {
        parent.resize(n + 1, 0);
        size.resize(n + 1, 1);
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

    void unionBySize(int u, int v)
    {

        int up_u = findUParent(u);
        int up_v = findUParent(v);

        if (up_u == up_v)
            return;
        if (size[up_v] > size[up_u])
        {
            parent[up_u] = up_v;
            size[up_v] += size[up_u];
        }
        else
        {
            parent[up_v] = up_u;
            size[up_u] += size[up_v];
        }

        // printParent();
    }
    void printParent()
    {
        for (int i = 0; i < parent.size(); i++)
        {
            cout << parent[i] << " ";
        }
        cout << endl;
    }
};

int main()
{
    DisjointSet d(7);

    d.unionBySize(1, 2);
    d.unionBySize(3, 2);
    d.unionBySize(4, 5);
    d.unionBySize(6, 7);
    d.unionBySize(5, 6);

    if (d.findUParent(3) == d.findUParent(7))
        cout << "same\n";
    else
        cout << "Notsame \n";

    d.unionBySize(3, 7);

    if (d.findUParent(3) == d.findUParent(7))
        cout << "same\n";
    else
        cout << "Notsame \n";

    d.printParent();
    d.findUParent(2);
    d.printParent();

    return 0;
}