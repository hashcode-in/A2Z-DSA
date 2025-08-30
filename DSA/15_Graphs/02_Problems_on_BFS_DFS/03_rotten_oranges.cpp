/*
PROBLEM: Rotten Oranges
DIFFICULTY: Medium
COMPANIES: Amazon, Microsoft, Google, Facebook, Bloomberg, Uber
LEETCODE: https://leetcode.com/problems/rotting-oranges/

PROBLEM STATEMENT:
You are given an m x n grid where each cell can have one of three values:
- 0 representing an empty cell,
- 1 representing a fresh orange, or
- 2 representing a rotten orange.

Every minute, any fresh orange that is 4-directionally adjacent (up, down, left, right) 
to a rotten orange becomes rotten.

Return the minimum number of minutes that must elapse until no cell has a fresh orange. 
If this is impossible, return -1.

Example 1:
Input: grid = [[2,1,1],[1,1,0],[0,1,1]]
Output: 4

Example 2:
Input: grid = [[2,1,1],[0,1,1],[1,0,1]]
Output: -1
Explanation: The orange in the bottom left corner (row 2, column 0) is never rotten, 
because rotting only happens 4-directionally.

Example 3:
Input: grid = [[0,2]]
Output: 0
Explanation: Since there are already no fresh oranges at minute 0, the answer is just 0.

APPROACH & INTUITION:
This is a classic multi-source BFS problem:
1. Find all initially rotten oranges and add them to a queue
2. Perform BFS from all rotten oranges simultaneously, marking fresh oranges as rotten
3. Keep track of time (minutes) as levels in the BFS
4. After BFS, check if any fresh oranges remain

TIME COMPLEXITY: O(m × n) where m and n are the dimensions of the grid
SPACE COMPLEXITY: O(m × n) for the queue in the worst case

SDE II INTERVIEW FOCUS:
- Recognizing this as a multi-source BFS problem
- Implementation of level-by-level BFS
- Handling edge cases (empty grid, no fresh oranges)
- Optimization for time/space complexity

VARIATIONS:
1. What if rotting can happen in 8 directions (including diagonals)?
2. What if some cells are barriers that block rotting?
3. What if rotting happens at different rates?
*/

#include <bits/stdc++.h>
using namespace std;

class RottenOranges {
public:
    // APPROACH 1: BFS (Standard Solution)
    static int orangesRotting(vector<vector<int>>& grid) {
        if (grid.empty() || grid[0].empty()) return 0;
        
        int m = grid.size(), n = grid[0].size();
        int freshCount = 0;
        queue<pair<int, int>> q; // {row, col}
        
        // Find all rotten oranges and count fresh oranges
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 2) {
                    q.push({i, j});
                } else if (grid[i][j] == 1) {
                    freshCount++;
                }
            }
        }
        
        // If there are no fresh oranges, return 0
        if (freshCount == 0) return 0;
        
        // If there are fresh oranges but no rotten ones, return -1
        if (q.empty()) return -1;
        
        // Directions: up, down, left, right
        int dx[] = {-1, 1, 0, 0};
        int dy[] = {0, 0, -1, 1};
        
        int minutes = 0;
        
        // BFS
        while (!q.empty()) {
            int size = q.size();
            bool anyFreshRotted = false; // Check if any fresh orange rotted in this minute
            
            for (int i = 0; i < size; i++) {
                auto [x, y] = q.front();
                q.pop();
                
                // Check all 4 directions
                for (int k = 0; k < 4; k++) {
                    int nx = x + dx[k];
                    int ny = y + dy[k];
                    
                    // If valid cell and has a fresh orange
                    if (nx >= 0 && nx < m && ny >= 0 && ny < n && grid[nx][ny] == 1) {
                        grid[nx][ny] = 2; // Rot the orange
                        q.push({nx, ny});
                        freshCount--;
                        anyFreshRotted = true;
                    }
                }
            }
            
            // If any fresh orange rotted in this minute, increment time
            if (anyFreshRotted) {
                minutes++;
            }
        }
        
        // If there are still fresh oranges left, return -1
        return freshCount > 0 ? -1 : minutes;
    }
    
    // APPROACH 2: BFS with Time Matrix
    // Alternative approach that directly stores minutes in the grid
    static int orangesRottingWithTimeMatrix(vector<vector<int>>& grid) {
        if (grid.empty() || grid[0].empty()) return 0;
        
        int m = grid.size(), n = grid[0].size();
        vector<vector<int>> timeMatrix(m, vector<int>(n, INT_MAX));
        queue<pair<int, int>> q;
        int freshCount = 0;
        
        // Initialize time matrix and queue
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 2) {
                    timeMatrix[i][j] = 0; // Rotten at time 0
                    q.push({i, j});
                } else if (grid[i][j] == 1) {
                    freshCount++;
                } else { // Empty cell
                    timeMatrix[i][j] = -1;
                }
            }
        }
        
        if (freshCount == 0) return 0;
        
        // Directions
        int dx[] = {-1, 1, 0, 0};
        int dy[] = {0, 0, -1, 1};
        
        // BFS
        while (!q.empty()) {
            auto [x, y] = q.front();
            q.pop();
            
            for (int k = 0; k < 4; k++) {
                int nx = x + dx[k];
                int ny = y + dy[k];
                
                if (nx >= 0 && nx < m && ny >= 0 && ny < n && 
                    grid[nx][ny] == 1 && timeMatrix[nx][ny] == INT_MAX) {
                    timeMatrix[nx][ny] = timeMatrix[x][y] + 1;
                    q.push({nx, ny});
                    freshCount--;
                }
            }
        }
        
        if (freshCount > 0) return -1;
        
        // Find the maximum time in the timeMatrix
        int maxTime = 0;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1 && timeMatrix[i][j] != INT_MAX) {
                    maxTime = max(maxTime, timeMatrix[i][j]);
                }
            }
        }
        
        return maxTime;
    }
    
    // APPROACH 3: BFS with Level-by-Level Processing
    // More explicit about processing level by level for time tracking
    static int orangesRottingLevelByLevel(vector<vector<int>>& grid) {
        if (grid.empty() || grid[0].empty()) return 0;
        
        int m = grid.size(), n = grid[0].size();
        queue<pair<int, int>> q;
        int freshCount = 0;
        
        // Initialize
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 2) {
                    q.push({i, j});
                } else if (grid[i][j] == 1) {
                    freshCount++;
                }
            }
        }
        
        // Edge cases
        if (freshCount == 0) return 0;
        if (q.empty()) return -1;
        
        // Directions
        int dx[] = {-1, 1, 0, 0};
        int dy[] = {0, 0, -1, 1};
        
        int minutes = 0;
        
        // BFS with explicit level handling
        while (!q.empty() && freshCount > 0) {
            int size = q.size();
            minutes++; // Increment time for this level
            
            for (int i = 0; i < size; i++) {
                auto [x, y] = q.front();
                q.pop();
                
                for (int k = 0; k < 4; k++) {
                    int nx = x + dx[k];
                    int ny = y + dy[k];
                    
                    if (nx >= 0 && nx < m && ny >= 0 && ny < n && grid[nx][ny] == 1) {
                        grid[nx][ny] = 2;
                        q.push({nx, ny});
                        freshCount--;
                    }
                }
            }
        }
        
        return freshCount == 0 ? minutes : -1;
    }
    
    // VARIATION: BFS with 8 Directions (including diagonals)
    static int orangesRotting8Dir(vector<vector<int>>& grid) {
        if (grid.empty() || grid[0].empty()) return 0;
        
        int m = grid.size(), n = grid[0].size();
        queue<pair<int, int>> q;
        int freshCount = 0;
        
        // Initialize
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 2) {
                    q.push({i, j});
                } else if (grid[i][j] == 1) {
                    freshCount++;
                }
            }
        }
        
        // Edge cases
        if (freshCount == 0) return 0;
        if (q.empty()) return -1;
        
        // Directions: 8 directions including diagonals
        int dx[] = {-1, -1, -1, 0, 0, 1, 1, 1};
        int dy[] = {-1, 0, 1, -1, 1, -1, 0, 1};
        
        int minutes = 0;
        
        // BFS
        while (!q.empty() && freshCount > 0) {
            int size = q.size();
            minutes++;
            
            for (int i = 0; i < size; i++) {
                auto [x, y] = q.front();
                q.pop();
                
                for (int k = 0; k < 8; k++) {
                    int nx = x + dx[k];
                    int ny = y + dy[k];
                    
                    if (nx >= 0 && nx < m && ny >= 0 && ny < n && grid[nx][ny] == 1) {
                        grid[nx][ny] = 2;
                        q.push({nx, ny});
                        freshCount--;
                    }
                }
            }
        }
        
        return freshCount == 0 ? minutes : -1;
    }
    
    // VARIATION: BFS with Barriers
    // Some cells (value 3) block the spread of rot
    static int orangesRottingWithBarriers(vector<vector<int>>& grid) {
        if (grid.empty() || grid[0].empty()) return 0;
        
        int m = grid.size(), n = grid[0].size();
        queue<pair<int, int>> q;
        int freshCount = 0;
        
        // Initialize
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 2) {
                    q.push({i, j});
                } else if (grid[i][j] == 1) {
                    freshCount++;
                }
                // grid[i][j] == 3 are barriers
            }
        }
        
        // Edge cases
        if (freshCount == 0) return 0;
        if (q.empty()) return -1;
        
        // Directions
        int dx[] = {-1, 1, 0, 0};
        int dy[] = {0, 0, -1, 1};
        
        int minutes = 0;
        
        // BFS
        while (!q.empty() && freshCount > 0) {
            int size = q.size();
            minutes++;
            
            for (int i = 0; i < size; i++) {
                auto [x, y] = q.front();
                q.pop();
                
                for (int k = 0; k < 4; k++) {
                    int nx = x + dx[k];
                    int ny = y + dy[k];
                    
                    if (nx >= 0 && nx < m && ny >= 0 && ny < n && 
                        grid[nx][ny] == 1) { // Not barrier (3)
                        grid[nx][ny] = 2;
                        q.push({nx, ny});
                        freshCount--;
                    }
                }
            }
        }
        
        return freshCount == 0 ? minutes : -1;
    }
};

// Test utilities
class TestUtils {
public:
    static void printGrid(vector<vector<int>>& grid) {
        for (auto& row : grid) {
            for (int cell : row) {
                cout << cell << " ";
            }
            cout << "\n";
        }
    }
    
    static vector<vector<int>> copyGrid(vector<vector<int>>& grid) {
        return vector<vector<int>>(grid);
    }
};

// Comprehensive test cases
int main() {
    cout << "=== ROTTEN ORANGES - COMPREHENSIVE TESTING ===\n\n";
    
    // Test Case 1: Standard example
    cout << "Test Case 1: Standard Example\n";
    vector<vector<int>> grid1 = {
        {2, 1, 1},
        {1, 1, 0},
        {0, 1, 1}
    };
    
    cout << "Original Grid:\n";
    TestUtils::printGrid(grid1);
    
    vector<vector<int>> grid1_copy1 = TestUtils::copyGrid(grid1);
    vector<vector<int>> grid1_copy2 = TestUtils::copyGrid(grid1);
    vector<vector<int>> grid1_copy3 = TestUtils::copyGrid(grid1);
    
    cout << "Standard BFS: " << RottenOranges::orangesRotting(grid1_copy1) << "\n";
    cout << "Time Matrix BFS: " << RottenOranges::orangesRottingWithTimeMatrix(grid1_copy2) << "\n";
    cout << "Level-by-Level BFS: " << RottenOranges::orangesRottingLevelByLevel(grid1_copy3) << "\n\n";
    
    // Test Case 2: Impossible to rot all oranges
    cout << "Test Case 2: Impossible (Isolated Fresh Orange)\n";
    vector<vector<int>> grid2 = {
        {2, 1, 1},
        {0, 1, 1},
        {1, 0, 1}
    };
    
    cout << "Original Grid:\n";
    TestUtils::printGrid(grid2);
    
    vector<vector<int>> grid2_copy = TestUtils::copyGrid(grid2);
    cout << "Standard BFS: " << RottenOranges::orangesRotting(grid2_copy) << "\n\n";
    
    // Test Case 3: Edge cases
    cout << "Test Case 3: Edge Cases\n";
    
    // No fresh oranges
    vector<vector<int>> grid3a = {
        {0, 2},
        {0, 0}
    };
    cout << "No fresh oranges: " << RottenOranges::orangesRotting(grid3a) << "\n";
    
    // No rotten oranges initially
    vector<vector<int>> grid3b = {
        {1, 1},
        {1, 1}
    };
    cout << "No rotten oranges: " << RottenOranges::orangesRotting(grid3b) << "\n";
    
    // Empty grid
    vector<vector<int>> grid3c = {};
    cout << "Empty grid: " << RottenOranges::orangesRotting(grid3c) << "\n\n";
    
    // Test Case 4: Variations
    cout << "Test Case 4: Variations\n";
    
    // 8-directional spread
    vector<vector<int>> grid4a = {
        {2, 1, 1},
        {1, 1, 0},
        {0, 1, 1}
    };
    cout << "8-directional spread: " << RottenOranges::orangesRotting8Dir(grid4a) << "\n";
    
    // With barriers
    vector<vector<int>> grid4b = {
        {2, 1, 1},
        {1, 3, 1}, // 3 is a barrier
        {0, 1, 1}
    };
    cout << "With barriers: " << RottenOranges::orangesRottingWithBarriers(grid4b) << "\n";
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. BFS vs DFS:
   - BFS is the natural choice for this problem because we're finding the minimum time
   - DFS wouldn't work well because it goes deep rather than level-by-level

2. Multi-source BFS:
   - Starting BFS from multiple points simultaneously
   - Level-by-level approach ensures minimum time

3. Time Complexity Analysis:
   - O(m × n) time as we visit each cell at most once
   - O(m × n) space for the queue in worst case

4. Edge Cases to Consider:
   - Empty grid
   - No fresh oranges initially
   - No rotten oranges initially
   - Isolated fresh oranges (impossible to rot all)

COMMON MISTAKES TO AVOID:
1. Forgetting to check if all oranges can be rotten
2. Not handling the case when there are no fresh oranges initially
3. Incorrect counting of minutes (incrementing for each orange vs. each level)
4. Not checking bounds properly
5. Modifying the grid when it should be preserved

RELATED PROBLEMS:
1. Number of Islands
2. Walls and Gates
3. 01 Matrix
4. Pacific Atlantic Water Flow
5. Shortest Path in Binary Matrix

REAL-WORLD APPLICATIONS:
1. Disease spread modeling
2. Contamination simulations
3. Network broadcast analysis
4. Information propagation in social networks
5. Fire spread simulation in forest management
*/
