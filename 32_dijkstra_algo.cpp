#include <bits/stdc++.h>
using namespace std;

/*
Time Complexity:
- Dijkstra with set (balanced BST): Each extract/insert O(log V) → O((V + E) log V)

Space Complexity:
- Distances + set + adjacency → O(V + E)
*/

class Solution {
public:
    vector<int> dijkstra(int n, vector<vector<int>> adj[], int source) {
        set<pair<int, int>> prioritySet;
        vector<int> distances(n, 1e8);

        distances[source] = 0;
        prioritySet.insert({0, source});

        while (!prioritySet.empty()) {
            int currentNode = prioritySet.begin()->second;
            int currentWeight = prioritySet.begin()->first;

            prioritySet.erase(prioritySet.begin());

            for (auto& edge : adj[currentNode]) {
                int neighborNode = edge[0];
                int edgeWeight = edge[1];

                if (currentWeight + edgeWeight < distances[neighborNode]) {
                    // Remove old distance if it exists
                    if (distances[neighborNode] != 1e8) {
                        prioritySet.erase({distances[neighborNode], neighborNode});
                    }

                    distances[neighborNode] = currentWeight + edgeWeight;
                    prioritySet.insert({distances[neighborNode], neighborNode});
                }
            }
        }
        return distances;
    }
};

int main() {
    return 0;
}
