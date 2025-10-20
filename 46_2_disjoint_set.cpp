#include <bits/stdc++.h>
using namespace std;

/*
Time Complexity (per operation):
- findParent with path compression: Amortized O(α(N))
- unionBySize: Amortized O(α(N))

Space Complexity:
- parent and size arrays: O(N)
*/

class DisjointSet {
    vector<int> parent, size;

public:
    DisjointSet(int n) {
        parent.resize(n + 1, 0);
        size.resize(n + 1, 1);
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

    void printParent() {
        for (int i = 0; i < parent.size(); i++) {
            cout << parent[i] << " ";
        }
        cout << endl;
    }
};

int main() {
    DisjointSet d(7);

    d.unionBySize(1, 2);
    d.unionBySize(3, 2);
    d.unionBySize(4, 5);
    d.unionBySize(6, 7);
    d.unionBySize(5, 6);

    if (d.findParent(3) == d.findParent(7)) {
        cout << "Same\n";
    } else {
        cout << "Not same\n";
    }

    d.unionBySize(3, 7);

    if (d.findParent(3) == d.findParent(7)) {
        cout << "Same\n";
    } else {
        cout << "Not same\n";
    }

    d.printParent();
    d.findParent(2);
    d.printParent();

    return 0;
}