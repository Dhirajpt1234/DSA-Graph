class Solution {
    public:
        int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
            /*
            Time Complexity:
            - Each edge can be relaxed up to k+1 times in worst case with heap ops
            - Approx: O((k + 1) · E log V)

            Space Complexity:
            - Adjacency + dist + heap → O(V + E)
            */
            vector<pair<int, int>> adj[n + 1];

            for (int i = 0; i < flights.size(); i++) {
                adj[flights[i][0]].push_back({flights[i][1], flights[i][2]});
            }

            priority_queue<
                pair<int, pair<int, int>>,
                vector<pair<int, pair<int, int>>>,
                greater<pair<int, pair<int, int>>>>
                pq;  // {k, {dist, node}}

            vector<int> dist(n, 1e8);

            dist[src] = 0;
            pq.push({0, {0, src}});

            while (!pq.empty()) {
                int step = pq.top().first;
                int currNode = pq.top().second.second;
                int currWt = pq.top().second.first;
                pq.pop();

                for (auto it : adj[currNode]) {
                    int adjNode = it.first;
                    int edgeWt = it.second;

                    int newWt = currWt + edgeWt;

                    if (newWt < dist[adjNode] && step <= k) {
                        dist[adjNode] = newWt;
                        pq.push({step + 1, {newWt, adjNode}});
                    }
                }
            }

            if (dist[dst] == 1e8) return -1;
            return dist[dst];
        }
    };