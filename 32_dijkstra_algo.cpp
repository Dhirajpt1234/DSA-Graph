#include <bits/stdc++.h>
using namespace std;

class Solution
{
public:
    vector<int> dijkstra(int n, vector<vector<int>> adj[], int S)
    {
        set<pair<int, int>> s;
        vector<int> dist(n, 1e8);

        dist[S] = 0;
        s.insert({0, S});

        while (!s.empty())
        {
            // pair<int, int> p = *(s.begin());

            // s.erase(s.begin());

            // int node = p.second;
            // int wt = p.first;

            int node = s.begin()->second;
            int wt = s.begin()->first;

            s.erase(s.begin());

            for (auto it : adj[node])
            {
                int currnode = it[0];
                int currwt = it[1];

                if (wt + currwt < dist[currnode])
                {
                    if (dist[currnode] != 1e8)
                        s.erase({dist[currnode], currnode});

                    dist[currnode] = wt + currwt;
                    s.insert({dist[currnode], currnode});
                }
            }
        }
        return dist;
    }
};

int main()
{

    return 0;
}
