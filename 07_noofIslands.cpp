/*
Time Complexity:
- BFS/DFS visits each cell at most once → O(N × M)

Space Complexity:
- Visited matrix/queue (worst-case all land) → O(N × M)
*/

class Solution {
private:
    bool isValid(int row, int col, int n, int m) {
        return (row >= 0 && row < n && col >= 0 && col < m);
    }
    
    void bfs(int startRow, int startCol, vector<vector<int>>& visited, vector<vector<char>>& grid) {
        int n = grid.size();
        int m = grid[0].size();
        
        queue<pair<int, int>> queue;
        
        visited[startRow][startCol] = 1;
        queue.push({startRow, startCol});
        
        // 8-directional movement: up, down, left, right, and 4 diagonals
        int deltaRow[] = {-1, -1, 0, 1, 1, 1, 0, -1};
        int deltaCol[] = {0, 1, 1, 1, 0, -1, -1, -1};
        
        while (!queue.empty()) {
            int currentRow = queue.front().first;
            int currentCol = queue.front().second;
            queue.pop();
            
            for (int i = 0; i < 8; i++) {
                int newRow = currentRow + deltaRow[i];
                int newCol = currentCol + deltaCol[i];
                
                if (isValid(newRow, newCol, n, m) && 
                    visited[newRow][newCol] == 0 && 
                    grid[newRow][newCol] == 'L') {
                    visited[newRow][newCol] = 1;
                    queue.push({newRow, newCol});
                }
            }
        }
    }

public:
    int countIslands(vector<vector<char>>& grid) {
        int n = grid.size();
        int m = grid[0].size();
        
        vector<vector<int>> visited(n, vector<int>(m, 0));
        int islandCount = 0;
        
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (visited[i][j] == 0 && grid[i][j] == 'L') {
                    islandCount++;
                    bfs(i, j, visited, grid);
                }
            }
        }
        
        return islandCount;
    }
};