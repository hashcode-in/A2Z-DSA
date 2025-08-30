/*
Problem: Grid Unique Paths 2 (DP-9)
Platform: LeetCode 63, TakeUForward DP Series
Difficulty: Medium

PROBLEM STATEMENT:
You are given an m x n integer array grid. There is a robot initially located at the top-left corner (i.e., grid[0][0]).
The robot tries to move to the bottom-right corner (i.e., grid[m - 1][n - 1]).
The robot can only move either down or right at any point in time.

An obstacle and space are marked as 1 and 0 respectively in grid. A path that the robot takes cannot include any square that is an obstacle.

Return the number of possible unique paths that the robot can take to reach the bottom-right corner.

EXAMPLES:
Input: obstacleGrid = [[0,0,0],[0,1,0],[0,0,0]]
Output: 2
Explanation: There is one obstacle in the middle of the 3x3 grid.
There are two ways to reach the bottom-right corner:
1. Right -> Right -> Down -> Down
2. Down -> Down -> Right -> Right

Input: obstacleGrid = [[0,1],[0,0]]
Output: 1

Input: obstacleGrid = [[1,0]]
Output: 0

APPROACH & INTUITION:
This is an extension of the basic unique paths problem with obstacles.

Key Insights:
1. Same as unique paths but some cells are blocked (obstacles)
2. If a cell has obstacle (grid[i][j] = 1), no paths can pass through it
3. If start or end cell has obstacle, answer is 0
4. For valid cells: dp[i][j] = dp[i-1][j] + dp[i][j-1] (if no obstacle)
5. For obstacle cells: dp[i][j] = 0

State Definition: dp[i][j] = number of unique paths to reach cell (i,j) from (0,0)
Recurrence: 
- If grid[i][j] == 1: dp[i][j] = 0 (obstacle)
- Else: dp[i][j] = dp[i-1][j] + dp[i][j-1]

Base Cases: 
- dp[0][0] = 1 if grid[0][0] == 0, else 0
- First row: dp[0][j] = dp[0][j-1] if grid[0][j] == 0, else 0
- First column: dp[i][0] = dp[i-1][0] if grid[i][0] == 0, else 0
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // APPROACH 1: Recursive Solution (Top-Down)
    // Time: O(2^(m+n)), Space: O(m+n) - recursion stack
    int solveRecursive(int i, int j, vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        
        // Out of bounds
        if (i >= m || j >= n) {
            return 0;
        }
        
        // Hit an obstacle
        if (grid[i][j] == 1) {
            return 0;
        }
        
        // Reached destination
        if (i == m - 1 && j == n - 1) {
            return 1;
        }
        
        // Move right and down
        int rightPaths = solveRecursive(i, j + 1, grid);
        int downPaths = solveRecursive(i + 1, j, grid);
        
        return rightPaths + downPaths;
    }
    
    // APPROACH 2: Memoization (Top-Down DP)
    // Time: O(m*n), Space: O(m*n) + O(m+n) recursion stack
    int solveMemoization(int i, int j, vector<vector<int>>& grid, vector<vector<int>>& memo) {
        int m = grid.size(), n = grid[0].size();
        
        // Out of bounds
        if (i >= m || j >= n) {
            return 0;
        }
        
        // Hit an obstacle
        if (grid[i][j] == 1) {
            return 0;
        }
        
        // Reached destination
        if (i == m - 1 && j == n - 1) {
            return 1;
        }
        
        // Check if already computed
        if (memo[i][j] != -1) {
            return memo[i][j];
        }
        
        // Move right and down
        int rightPaths = solveMemoization(i, j + 1, grid, memo);
        int downPaths = solveMemoization(i + 1, j, grid, memo);
        
        return memo[i][j] = rightPaths + downPaths;
    }
    
    // APPROACH 3: Tabulation (Bottom-Up DP)
    // Time: O(m*n), Space: O(m*n)
    int solveTabulation(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        
        // If start or end has obstacle, no path possible
        if (grid[0][0] == 1 || grid[m-1][n-1] == 1) {
            return 0;
        }
        
        // dp[i][j] = number of paths to reach (i,j) from (0,0)
        vector<vector<int>> dp(m, vector<int>(n, 0));
        
        // Base case: starting point
        dp[0][0] = 1;
        
        // Fill first row
        for (int j = 1; j < n; j++) {
            if (grid[0][j] == 0) {
                dp[0][j] = dp[0][j-1]; // Can reach if previous cell is reachable and current is not obstacle
            }
            // If obstacle, dp[0][j] remains 0
        }
        
        // Fill first column
        for (int i = 1; i < m; i++) {
            if (grid[i][0] == 0) {
                dp[i][0] = dp[i-1][0]; // Can reach if previous cell is reachable and current is not obstacle
            }
            // If obstacle, dp[i][0] remains 0
        }
        
        // Fill the rest of the DP table
        for (int i = 1; i < m; i++) {
            for (int j = 1; j < n; j++) {
                if (grid[i][j] == 0) { // No obstacle
                    dp[i][j] = dp[i-1][j] + dp[i][j-1];
                }
                // If obstacle, dp[i][j] remains 0
            }
        }
        
        return dp[m-1][n-1];
    }
    
    // APPROACH 4: Space Optimized Tabulation (1D Array)
    // Time: O(m*n), Space: O(n)
    int solveSpaceOptimized(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        
        // If start or end has obstacle, no path possible
        if (grid[0][0] == 1 || grid[m-1][n-1] == 1) {
            return 0;
        }
        
        // Only need previous row to compute current row
        vector<int> prev(n, 0);
        
        // Initialize first row
        prev[0] = 1; // Starting point
        for (int j = 1; j < n; j++) {
            if (grid[0][j] == 0) {
                prev[j] = prev[j-1];
            }
            // If obstacle, prev[j] remains 0
        }
        
        // Process remaining rows
        for (int i = 1; i < m; i++) {
            vector<int> curr(n, 0);
            
            // First column
            if (grid[i][0] == 0) {
                curr[0] = prev[0];
            }
            
            // Rest of the columns
            for (int j = 1; j < n; j++) {
                if (grid[i][j] == 0) {
                    curr[j] = prev[j] + curr[j-1]; // from top + from left
                }
                // If obstacle, curr[j] remains 0
            }
            
            prev = curr;
        }
        
        return prev[n-1];
    }
    
    // APPROACH 5: In-place Space Optimization
    // Time: O(m*n), Space: O(n)
    int solveSpaceOptimizedInPlace(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        
        // If start or end has obstacle, no path possible
        if (grid[0][0] == 1 || grid[m-1][n-1] == 1) {
            return 0;
        }
        
        vector<int> dp(n, 0);
        dp[0] = 1; // Starting point
        
        // Process each row
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1) {
                    dp[j] = 0; // Obstacle, no paths
                } else if (j > 0) {
                    dp[j] += dp[j-1]; // Add paths from left
                }
            }
        }
        
        return dp[n-1];
    }
    
    // APPROACH 6: Alternative DP (Modify input grid)
    // Time: O(m*n), Space: O(1) - if we can modify input
    int solveInPlaceModification(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        
        // If start has obstacle, no path possible
        if (grid[0][0] == 1) {
            return 0;
        }
        
        // Use the grid itself as DP table
        // Convert obstacles from 1 to 0, and paths from 0 to path count
        grid[0][0] = 1; // Starting point has 1 path
        
        // Fill first row
        for (int j = 1; j < n; j++) {
            grid[0][j] = (grid[0][j] == 0 && grid[0][j-1] > 0) ? 1 : 0;
        }
        
        // Fill first column
        for (int i = 1; i < m; i++) {
            grid[i][0] = (grid[i][0] == 0 && grid[i-1][0] > 0) ? 1 : 0;
        }
        
        // Fill the rest
        for (int i = 1; i < m; i++) {
            for (int j = 1; j < n; j++) {
                if (grid[i][j] == 0) {
                    grid[i][j] = grid[i-1][j] + grid[i][j-1];
                } else {
                    grid[i][j] = 0; // Obstacle
                }
            }
        }
        
        return grid[m-1][n-1];
    }
    
    // Main function to solve the problem
    int uniquePathsWithObstacles(vector<vector<int>>& obstacleGrid) {
        return solveSpaceOptimizedInPlace(obstacleGrid);
    }
};

// Test function
void testUniquePathsWithObstacles() {
    Solution sol;
    
    // Test Case 1
    vector<vector<int>> grid1 = {{0,0,0},{0,1,0},{0,0,0}};
    cout << "Test 1 - Expected: 2, Got: " << sol.uniquePathsWithObstacles(grid1) << endl;
    
    // Test Case 2
    vector<vector<int>> grid2 = {{0,1},{0,0}};
    cout << "Test 2 - Expected: 1, Got: " << sol.uniquePathsWithObstacles(grid2) << endl;
    
    // Test Case 3: Start blocked
    vector<vector<int>> grid3 = {{1,0}};
    cout << "Test 3 - Expected: 0, Got: " << sol.uniquePathsWithObstacles(grid3) << endl;
    
    // Test Case 4: End blocked
    vector<vector<int>> grid4 = {{0,1}};
    cout << "Test 4 - Expected: 0, Got: " << sol.uniquePathsWithObstacles(grid4) << endl;
    
    // Test Case 5: No obstacles
    vector<vector<int>> grid5 = {{0,0,0},{0,0,0}};
    cout << "Test 5 - Expected: 3, Got: " << sol.uniquePathsWithObstacles(grid5) << endl;
    
    // Test Case 6: All obstacles except path
    vector<vector<int>> grid6 = {{0,0},{1,0}};
    cout << "Test 6 - Expected: 1, Got: " << sol.uniquePathsWithObstacles(grid6) << endl;
    
    // Test Case 7: Complex grid
    vector<vector<int>> grid7 = {
        {0,0,0,0},
        {0,1,0,0},
        {0,0,1,0},
        {0,0,0,0}
    };
    cout << "Test 7 - Expected: 4, Got: " << sol.uniquePathsWithObstacles(grid7) << endl;
    
    // Performance comparison
    vector<vector<int>> largeGrid(50, vector<int>(50, 0));
    // Add some random obstacles
    for (int i = 0; i < 50; i++) {
        for (int j = 0; j < 50; j++) {
            if (rand() % 10 == 0 && !(i == 0 && j == 0) && !(i == 49 && j == 49)) {
                largeGrid[i][j] = 1; // 10% chance of obstacle
            }
        }
    }
    
    auto start = chrono::high_resolution_clock::now();
    int result = sol.solveTabulation(largeGrid);
    auto end = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
    
    cout << "Large test (50x50 with obstacles): " << result << " (Time: " << duration.count() << " μs)" << endl;
}

int main() {
    testUniquePathsWithObstacles();
    return 0;
}

/*
COMPLEXITY ANALYSIS:

1. Recursive Solution:
   - Time: O(2^(m+n)) - exponential due to overlapping subproblems
   - Space: O(m+n) - recursion stack depth
   - Issues: Very slow for large grids

2. Memoization:
   - Time: O(m*n) - each cell computed once
   - Space: O(m*n) + O(m+n) - DP table + recursion stack
   - Optimization: Eliminates repeated subproblems

3. Tabulation:
   - Time: O(m*n) - process each cell once
   - Space: O(m*n) - 2D DP table
   - Benefits: Iterative, clear logic flow

4. Space Optimized (1D):
   - Time: O(m*n) - same time complexity
   - Space: O(n) - only need previous row
   - Key insight: current cell depends only on top and left

5. In-place Space Optimization:
   - Time: O(m*n) - same time complexity
   - Space: O(n) - single array for DP
   - Most space-efficient approach

6. In-place Modification:
   - Time: O(m*n) - same time complexity
   - Space: O(1) - modify input grid directly
   - Trade-off: destroys input but uses no extra space

KEY INSIGHTS FOR INTERVIEWS:

1. Problem Recognition:
   - Extension of basic unique paths with constraints
   - Obstacles block paths completely
   
2. Constraint Handling:
   - Check for obstacles before computing paths
   - Early termination if start/end blocked
   
3. Base Case Modifications:
   - First row/column paths can be blocked by obstacles
   - Propagate blockage effects
   
4. Edge Cases:
   - Start cell blocked → return 0
   - End cell blocked → return 0
   - No obstacles → same as basic unique paths
   
5. Space Optimization:
   - Same techniques as basic unique paths
   - Obstacle checking doesn't change space complexity

COMMON MISTAKES:
1. Not handling start/end cell obstacles
2. Wrong base case initialization with obstacles
3. Forgetting to check obstacles in first row/column
4. Not propagating obstacle effects properly
5. Off-by-one errors in boundary conditions

INTERVIEW DISCUSSION POINTS:

1. "How does this differ from basic unique paths?"
   - Additional constraint checking for obstacles
   - Same DP structure but with conditional updates
   
2. "What if obstacles can be removed?"
   - Different problem: need to consider cost of removal
   - Might need 3D DP: [row][col][obstacles_removed]
   
3. "What if robot can move in all 4 directions?"
   - Need visited array to avoid cycles
   - BFS/DFS approach instead of DP
   
4. "How to handle very large grids with many obstacles?"
   - Space optimization becomes more important
   - Consider sparse representation if many obstacles
   
5. "What if we want the actual paths, not just count?"
   - Need to store path information
   - Backtracking from DP table

VARIATIONS TO CONSIDER:
1. Minimum path sum with obstacles
2. Maximum path sum avoiding obstacles
3. Shortest path with obstacle removal
4. Dynamic obstacles (time-dependent)
5. Multiple robots with obstacles

This problem teaches:
- Constraint handling in DP
- Conditional state transitions
- Edge case management
- Space optimization with constraints
- Real-world problem modeling
*/
