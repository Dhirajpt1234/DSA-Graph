class Solution {
private:
    /*
    Time Complexity:
    - Grid Dijkstra with min-heap over N×M cells → O((N·M) log (N·M))

    Space Complexity:
    - Distance grid + heap → O(N·M)
    */
    bool isValidPoint(int row, int col, int numRows, int numCols) {
        return row >= 0 && col >= 0 && row < numRows && col < numCols;
    }
    
    void printDistanceMatrix(vector<vector<int>>& distanceMatrix) {
        int numRows = distanceMatrix.size();
        int numCols = distanceMatrix[0].size();
        cout << "-------------\n";
        for (int row = 0; row < numRows; row++) {
            for (int col = 0; col < numCols; col++) {
                cout << distanceMatrix[row][col] << " ";
            }
            cout << endl;
        }
        cout << "-------------\n";
    }

public:
    int minimumEffortPath(vector<vector<int>>& heights) {
        // Dijkstra's algorithm
        
        int numRows = heights.size();
        int numCols = heights[0].size();
        
        vector<vector<int>> minEffortToReach(numRows, vector<int>(numCols, 1e8));
        
        priority_queue<
            pair<int, pair<int, int>>,
            vector<pair<int, pair<int, int>>>,
            greater<pair<int, pair<int, int>>>
        > minHeap;
        
        minEffortToReach[0][0] = 0;  // dist array initialized with infinity.
        minHeap.push({0, {0, 0}});
        
        int rowDirections[4] = {-1, 0, 1, 0};  // up, right, down, left
        int colDirections[4] = {0, 1, 0, -1};  // up, right, down, left
        
        while (!minHeap.empty()) {
            int currentEffort = minHeap.top().first;
            int currentRow = minHeap.top().second.first;
            int currentCol = minHeap.top().second.second;
            
            minHeap.pop();
            
            // cout << currentRow << "  --  " << currentCol << endl;
            
            for (int direction = 0; direction < 4; direction++) {
                int nextRow = currentRow + rowDirections[direction];
                int nextCol = currentCol + colDirections[direction];
                
                if (isValidPoint(nextRow, nextCol, numRows, numCols)) {
                    int heightDifference = abs(heights[nextRow][nextCol] - heights[currentRow][currentCol]);
                    int newEffort = max(currentEffort, heightDifference);
                    
                    if (newEffort < minEffortToReach[nextRow][nextCol]) {
                        minEffortToReach[nextRow][nextCol] = newEffort;
                        minHeap.push({minEffortToReach[nextRow][nextCol], {nextRow, nextCol}});
                    }
                }
            }
            
            // printDistanceMatrix(minEffortToReach);
        }
        
        return minEffortToReach[numRows-1][numCols-1];
    }
};