#include <bits/stdc++.h>
using namespace std;

/*
Time Complexity (per operation):
- findParent with path compression: Amortized O(α(N))
- unionByRank: Amortized O(α(N))

Space Complexity:
- parent and rank arrays: O(N)
*/

class DisjointSet {
    vector<int> rank, parent;

public:
    DisjointSet(int n) {
        rank.resize(n + 1, 0);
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

    void unionByRank(int u, int v) {
        int parentU = findParent(u);
        int parentV = findParent(v);

        if (parentU == parentV) {
            return;
        }

        int rankU = rank[parentU];
        int rankV = rank[parentV];

        if (rankU > rankV) {
            parent[parentV] = parentU;
        } else if (rankV > rankU) {
            parent[parentU] = parentV;
        } else {
            rank[parentU]++;
            parent[parentV] = parentU;
        }
    }
};

int main() {
    DisjointSet d(7);

    d.unionByRank(1, 2);
    d.unionByRank(3, 2);
    d.unionByRank(4, 5);
    d.unionByRank(6, 7);
    d.unionByRank(5, 6);

    if (d.findParent(3) == d.findParent(7)) {
        cout << "Same";
    } else {
        cout << "Not same";
    }

    d.unionByRank(3, 7);

    if (d.findParent(3) == d.findParent(7)) {
        cout << "Same";
    } else {
        cout << "Not same";
    }

    return 0;
}
