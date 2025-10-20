#include <bits/stdc++.h>
using namespace std;

/*
Time Complexity:
- Relaxation done V-1 times over all edges → O(V · E)
- Negative cycle check runs over all edges → O(E)
- Overall: O(V · E)

Space Complexity:
- Distance array: O(V)
*/

/*  Function to implement Bellman Ford
 *   edges: vector of vectors which represents the graph
 *   S: source vertex to start traversing graph with
 *   V: number of vertices
 */
vector<int> bellman_ford(int V, vector<vector<int>>& edges, int source) {
    vector<int> distances(V, 1e8);
    distances[source] = 0;
    
    // Relax edges V-1 times
    for (int i = 0; i < V - 1; i++) {
        for (auto& edge : edges) {
            int from = edge[0];
            int to = edge[1];
            int weight = edge[2];

            if (distances[from] != 1e8 && distances[from] + weight < distances[to]) {
                distances[to] = weight + distances[from];
            }
        }
    }

    // Checking for negative weight cycles on the nth iteration
    for (auto& edge : edges) {
        int from = edge[0];
        int to = edge[1];
        int weight = edge[2];

        if (distances[from] != 1e8 && distances[from] + weight < distances[to]) {
            return {-1}; // Negative cycle detected
        }
    }

    return distances;
}
