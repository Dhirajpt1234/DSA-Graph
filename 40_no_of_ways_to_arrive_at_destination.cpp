#define ll long long


class Solution {
    // Modulo for counting number of shortest paths
    const int mod = 1e9 + 7;
public:
    int countPaths(int n, vector<vector<int>>& roads) {
        /*
        Time Complexity:
        - Dijkstra with min-heap over V nodes and E edges → O((V + E) log V)

        Space Complexity:
        - Adjacency + dist + ways arrays + heap → O(V + E)
        */

        // Undirected adjacency list: pair<neighbor, travel_time>
        vector<pair<ll, ll>> adj[n];

        // Build graph
        for (int i = 0; i < roads.size(); i++) {
            adj[roads[i][0]].push_back({roads[i][1], roads[i][2]});
            adj[roads[i][1]].push_back({roads[i][0], roads[i][2]});
        }

        // ways[i]: number of shortest paths to reach i
        vector<int> ways(n, 0);
        // dist[i]: shortest travel time to reach i
        vector<ll> dist(n, LONG_MAX);

        // Min-heap by (time, node)
        priority_queue<
            pair<ll, ll>, 
            vector<pair<ll, ll>>, 
            greater<pair<ll, ll>>
            > pq;

        // Initialize source node 0
        dist[0] = 0;
        ways[0] = 1;
        pq.push({0, 0});

        // Dijkstra's algorithm with path counting
        while (!pq.empty()) {

            ll node = pq.top().second;
            ll time = pq.top().first;

            pq.pop();

            int currWays = ways[node];

            for (auto it : adj[node]) {
                ll nextNode = it.first;
                ll addTime = it.second;

                // Found another shortest path to nextNode -> add ways
                if (time + addTime == dist[nextNode]) {
                    ways[nextNode] = ((ways[nextNode] % mod) + (currWays % mod)) % mod;
                // Found a strictly better (shorter) path -> update dist and reset ways
                } else if (time + addTime < dist[nextNode]) {
                    ways[nextNode] = ways[node];
                    dist[nextNode] = time + addTime;
                    pq.push({dist[nextNode], nextNode});
                }
            }
        }

        // Number of shortest paths to destination node n-1
        return ways[n - 1] % mod;
    }
};