/*
Time Complexity:
- Multi-source BFS over the grid → O(N × M)

Space Complexity:
- Visited grid + queue in worst case → O(N × M)

https://www.geeksforgeeks.org/problems/rotten-oranges2536/1

class Solution
{
public:
    int orangesRotting(vector<vector<int>> &grid)
    {
        int n = grid.size();
        int m = grid[0].size();

        vector<vector<int>> vis(n, vector<int>(m, 0));
        queue<pair<pair<int, int>, int>> q; // { { x , y } , t }
        int mx = 0;

        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < m; j++)
            {
                if (grid[i][j] == 2)
                {
                    cout << i << " " << j << "::: ";
                    q.push({{i, j}, 0});
                    vis[i][j] = 1;
                }
            }
        }

        while (!q.empty())
        {
            int i = q.front().first.first;
            int j = q.front().first.second;
            int t = q.front().second;
            q.pop();

            for (int row = i - 1; row <= i + 1; row++)
            {
                int col = j;
                if (row >= 0 && row < n && col >= 0 && col < m && vis[row][col] == 0 && grid[row][col] == 1)
                {
                    vis[row][col] = 1;
                    grid[row][col] = 2;
                    // cout<<row<<" "<<col<<" == ";
                    q.push({{row, col}, t + 1});
                    mx = max(t + 1, mx);
                }
            }

            for (int col = j - 1; col <= j + 1; col++)
            {
                int row = i;
                if (row >= 0 && row < n && col >= 0 && col < m && vis[row][col] == 0 && grid[row][col] == 1)
                {
                    vis[row][col] = 1;
                    grid[row][col] = 2;
                    // cout<<row<<" "<<col<<" // ";
                    q.push({{row, col}, t + 1});
                    mx = max(t + 1, mx);
                }
            }
        }

        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < m; j++)
            {
                if (grid[i][j] == 1)
                    return -1;
            }
            cout << endl;
        }
        return mx;
    }
};




*/