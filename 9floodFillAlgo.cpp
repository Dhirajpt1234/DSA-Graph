/*
Time Complexity:
- DFS/BFS floods each pixel at most once → O(N × M)

Space Complexity:
- Visited grid/recursion stack/queue → O(N × M)





class Solution {
public:
    void dfs(int i , int j , int color , int n  , int m ,int pre ,   vector<vector<int>> & vis , vector<vector<int>> & grid,vector<vector<int>> & image)
    {
        vis[i][j] = 1;
        grid[i][j] = color;

        for(int row = i-1 ; row <= i+1 ; row++)
        {
            int col = j;

            if(row >= 0 && row < n && col >= 0 && col < m && vis[row][col]  == 0 && image[row][col] == pre )
            {
                // cout<<row<<" "<<col<<"----";
                dfs(row , col , color , n , m  ,pre ,  vis , grid  , image);
            }
        }

        for(int col = j-1 ; col <= j+1  ; col++)
        {
            int row = i;
            if(row >= 0 && row < n && col >= 0 && col < m && vis[row][col] == 0 && image[row][col] == pre )
            {
                // cout<<row<<" "<<col<<"====";
                dfs(row , col , color , n , m  , pre , vis , grid  , image);
            }
        }

    }
    vector<vector<int>> floodFill(vector<vector<int>>& image, int sr, int sc, int color) {
        int n = image.size();
        int m = image[0].size();
        vector<vector<int>> grid(n , vector<int> (m , 0));
        for(int i = 0 ; i< n;i++)
        {
            for(int j = 0 ; j < m ; j++)
            {
                grid[i][j] = image[i][j];
            }
        }
        int pre = image[sr][sc];
        vector<vector<int>> vis(n , vector<int> (m , 0));
        dfs(sr , sc , color  , n , m , pre , vis , grid , image);
        return grid;


    }
};






*/