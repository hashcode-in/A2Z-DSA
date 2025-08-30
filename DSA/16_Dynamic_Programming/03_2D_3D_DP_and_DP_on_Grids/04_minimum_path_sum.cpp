/*
Problem: Minimum Path Sum in Grid (DP-10)
Platform: LeetCode 64, TakeUForward DP Series
Difficulty: Medium

PROBLEM STATEMENT:
Given a m x n grid filled with non-negative numbers, find a path from top left to bottom right, 
which minimizes the sum of all numbers along its path.

Note: You can only move either down or right at any point in time.

EXAMPLES:
Input: grid = [[1,3,1],[1,5,1],[4,2,1]]
Output: 7
Explanation: Because the path 1 → 3 → 1 → 1 → 1 minimizes the sum.

Input: grid = [[1,2,3],[4,5,6]]
Output: 12
Explanation: Path is 1 → 2 → 3 → 6 = 12

APPROACH & INTUITION:
This is a classic 2D DP problem on grids with optimization objective.

Key Insights:
1. Similar to unique paths but instead of counting, we're minimizing sum
2. To reach cell (i,j), we must come from either (i-1,j) or (i,j-1)
3. Choose the path that gives minimum sum: min(dp[i-1][j], dp[i][j-1]) + grid[i][j]
4. Base cases: First row and first column have cumulative sums

State Definition: dp[i][j] = minimum path sum to reach cell (i,j) from (0,0)
Recurrence: dp[i][j] = grid[i][j] + min(dp[i-1][j], dp[i][j-1])
Base Cases: 
- dp[0][0] = grid[0][0]
- dp[0][j] = dp[0][j-1] + grid[0][j] (first row)
- dp[i][0] = dp[i-1][0] + grid[i][0] (first column)
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // APPROACH 1: Recursive Solution (Top-Down)
    // Time: O(2^(m+n)), Space: O(m+n) - recursion stack
    int solveRecursive(int i, int j, vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        
        // Base case: reached destination
        if (i == m - 1 && j == n - 1) {
            return grid[i][j];
        }
        
        // Out of bounds
        if (i >= m || j >= n) {
            return INT_MAX; // Invalid path
        }
        
        // Move right and down, choose minimum
        int rightPath = solveRecursive(i, j + 1, grid);
        int downPath = solveRecursive(i + 1, j, grid);
        
        return grid[i][j] + min(rightPath, downPath);
    }
    
    // APPROACH 2: Memoization (Top-Down DP)
    // Time: O(m*n), Space: O(m*n) + O(m+n) recursion stack
    int solveMemoization(int i, int j, vector<vector<int>>& grid, vector<vector<int>>& memo) {
        int m = grid.size(), n = grid[0].size();
        
        // Base case: reached destination
        if (i == m - 1 && j == n - 1) {
            return grid[i][j];
        }
        
        // Out of bounds
        if (i >= m || j >= n) {
            return INT_MAX; // Invalid path
        }
        
        // Check if already computed
        if (memo[i][j] != -1) {
            return memo[i][j];
        }
        
        // Move right and down, choose minimum
        int rightPath = solveMemoization(i, j + 1, grid, memo);
        int downPath = solveMemoization(i + 1, j, grid, memo);
        
        return memo[i][j] = grid[i][j] + min(rightPath, downPath);
    }
    
    // APPROACH 3: Tabulation (Bottom-Up DP)
    // Time: O(m*n), Space: O(m*n)
    int solveTabulation(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        
        // dp[i][j] = minimum path sum to reach (i,j) from (0,0)
        vector<vector<int>> dp(m, vector<int>(n, 0));
        
        // Base case: starting point
        dp[0][0] = grid[0][0];
        
        // Fill first row (can only come from left)
        for (int j = 1; j < n; j++) {
            dp[0][j] = dp[0][j-1] + grid[0][j];
        }
        
        // Fill first column (can only come from top)
        for (int i = 1; i < m; i++) {
            dp[i][0] = dp[i-1][0] + grid[i][0];
        }
        
        // Fill the rest of the DP table
        for (int i = 1; i < m; i++) {
            for (int j = 1; j < n; j++) {
                dp[i][j] = grid[i][j] + min(dp[i-1][j], dp[i][j-1]);
            }
        }
        
        return dp[m-1][n-1];
    }
    
    // APPROACH 4: Space Optimized Tabulation (1D Array)
    // Time: O(m*n), Space: O(n)
    int solveSpaceOptimized(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        
        // Only need previous row to compute current row
        vector<int> prev(n, 0);
        
        // Initialize first row
        prev[0] = grid[0][0];
        for (int j = 1; j < n; j++) {
            prev[j] = prev[j-1] + grid[0][j];
        }
        
        // Process remaining rows
        for (int i = 1; i < m; i++) {
            vector<int> curr(n, 0);
            
            // First column (can only come from top)
            curr[0] = prev[0] + grid[i][0];
            
            // Rest of the columns
            for (int j = 1; j < n; j++) {
                curr[j] = grid[i][j] + min(prev[j], curr[j-1]); // from top, from left
            }
            
            prev = curr;
        }
        
        return prev[n-1];
    }
    
    // APPROACH 5: In-place Space Optimization
    // Time: O(m*n), Space: O(n)
    int solveSpaceOptimizedInPlace(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        
        vector<int> dp(n, 0);
        
        // Initialize first row
        dp[0] = grid[0][0];
        for (int j = 1; j < n; j++) {
            dp[j] = dp[j-1] + grid[0][j];
        }
        
        // Process each row
        for (int i = 1; i < m; i++) {
            dp[0] += grid[i][0]; // First column
            
            for (int j = 1; j < n; j++) {
                dp[j] = grid[i][j] + min(dp[j], dp[j-1]); // min(from top, from left)
            }
        }
        
        return dp[n-1];
    }
    
    // APPROACH 6: Modify Input Grid (O(1) space)
    // Time: O(m*n), Space: O(1) - if we can modify input
    int solveInPlaceModification(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        
        // Fill first row (cumulative sum)
        for (int j = 1; j < n; j++) {
            grid[0][j] += grid[0][j-1];
        }
        
        // Fill first column (cumulative sum)
        for (int i = 1; i < m; i++) {
            grid[i][0] += grid[i-1][0];
        }
        
        // Fill the rest
        for (int i = 1; i < m; i++) {
            for (int j = 1; j < n; j++) {
                grid[i][j] += min(grid[i-1][j], grid[i][j-1]);
            }
        }
        
        return grid[m-1][n-1];
    }
    
    // APPROACH 7: Alternative DP (Bottom-Right to Top-Left)
    // Time: O(m*n), Space: O(m*n)
    int solveAlternativeDP(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        
        // dp[i][j] = minimum path sum from (i,j) to (m-1,n-1)
        vector<vector<int>> dp(m, vector<int>(n, 0));
        
        // Base case: destination
        dp[m-1][n-1] = grid[m-1][n-1];
        
        // Fill last row (can only go right)
        for (int j = n-2; j >= 0; j--) {
            dp[m-1][j] = grid[m-1][j] + dp[m-1][j+1];
        }
        
        // Fill last column (can only go down)
        for (int i = m-2; i >= 0; i--) {
            dp[i][n-1] = grid[i][n-1] + dp[i+1][n-1];
        }
        
        // Fill the rest of the table
        for (int i = m-2; i >= 0; i--) {
            for (int j = n-2; j >= 0; j--) {
                dp[i][j] = grid[i][j] + min(dp[i+1][j], dp[i][j+1]); // down, right
            }
        }
        
        return dp[0][0];
    }
    
    // Main function to solve the problem
    int minPathSum(vector<vector<int>>& grid) {
        return solveSpaceOptimizedInPlace(grid);
    }
};

// Test function
void testMinPathSum() {
    Solution sol;
    
    // Test Case 1
    vector<vector<int>> grid1 = {{1,3,1},{1,5,1},{4,2,1}};
    cout << "Test 1 - Expected: 7, Got: " << sol.minPathSum(grid1) << endl;
    
    // Test Case 2
    vector<vector<int>> grid2 = {{1,2,3},{4,5,6}};
    cout << "Test 2 - Expected: 12, Got: " << sol.minPathSum(grid2) << endl;
    
    // Test Case 3: Single cell
    vector<vector<int>> grid3 = {{5}};
    cout << "Test 3 - Expected: 5, Got: " << sol.minPathSum(grid3) << endl;
    
    // Test Case 4: Single row
    vector<vector<int>> grid4 = {{1,2,3,4,5}};
    cout << "Test 4 - Expected: 15, Got: " << sol.minPathSum(grid4) << endl;
    
    // Test Case 5: Single column
    vector<vector<int>> grid5 = {{1},{2},{3},{4}};
    cout << "Test 5 - Expected: 10, Got: " << sol.minPathSum(grid5) << endl;
    
    // Test Case 6: All same values
    vector<vector<int>> grid6 = {{1,1,1},{1,1,1},{1,1,1}};
    cout << "Test 6 - Expected: 5, Got: " << sol.minPathSum(grid6) << endl;
    
    // Test Case 7: Large values
    vector<vector<int>> grid7 = {{1,4,8,6,2,2,1,7},{4,7,3,1,4,5,5,1},{8,8,2,1,1,8,0,1},{8,9,2,9,8,0,8,9},{5,7,5,7,1,8,5,5},{7,0,9,4,5,6,5,6},{4,9,9,7,9,1,9,0}};
    cout << "Test 7 - Expected: 47, Got: " << sol.minPathSum(grid7) << endl;
    
    // Performance comparison for different approaches
    vector<vector<int>> largeGrid(100, vector<int>(100));
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            largeGrid[i][j] = rand() % 10 + 1; // Random values 1-10
        }
    }
    
    auto start = chrono::high_resolution_clock::now();
    int result1 = sol.solveTabulation(largeGrid);
    auto end = chrono::high_resolution_clock::now();
    auto duration1 = chrono::duration_cast<chrono::microseconds>(end - start);
    
    // Reset grid for fair comparison
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            largeGrid[i][j] = rand() % 10 + 1;
        }
    }
    
    start = chrono::high_resolution_clock::now();
    int result2 = sol.solveSpaceOptimizedInPlace(largeGrid);
    end = chrono::high_resolution_clock::now();
    auto duration2 = chrono::duration_cast<chrono::microseconds>(end - start);
    
    cout << "\nPerformance Comparison (100x100 grid):" << endl;
    cout << "Tabulation: " << result1 << " (Time: " << duration1.count() << " μs)" << endl;
    cout << "Space Optimized: " << result2 << " (Time: " << duration2.count() << " μs)" << endl;
    
    // Verify with small example manually
    vector<vector<int>> manual = {{1,3,1},{1,5,1},{4,2,1}};
    cout << "\nManual verification:" << endl;
    cout << "Grid: [[1,3,1],[1,5,1],[4,2,1]]" << endl;
    cout << "Path: 1->3->1->1->1 = 7" << endl;
    cout << "Alternative: 1->1->5->1->1 = 9" << endl;
    cout << "Alternative: 1->1->4->2->1 = 9" << endl;
    cout << "Minimum: 7" << endl;
}

int main() {
    testMinPathSum();
    return 0;
}

/*
COMPLEXITY ANALYSIS:

1. Recursive Solution:
   - Time: O(2^(m+n)) - exponential due to overlapping subproblems
   - Space: O(m+n) - recursion stack depth
   - Issues: Very slow for large grids, many repeated calculations

2. Memoization:
   - Time: O(m*n) - each cell computed once
   - Space: O(m*n) + O(m+n) - DP table + recursion stack
   - Optimization: Eliminates repeated subproblems

3. Tabulation:
   - Time: O(m*n) - process each cell once
   - Space: O(m*n) - 2D DP table
   - Benefits: Iterative, clear logic, no recursion overhead

4. Space Optimized (1D):
   - Time: O(m*n) - same time complexity
   - Space: O(n) - only need previous row
   - Key insight: current cell depends only on top and left cells

5. In-place Space Optimization:
   - Time: O(m*n) - same time complexity
   - Space: O(n) - single array for DP
   - Most space-efficient approach without modifying input

6. In-place Modification:
   - Time: O(m*n) - same time complexity
   - Space: O(1) - modify input grid directly
   - Trade-off: destroys input but uses no extra space

7. Alternative DP:
   - Time: O(m*n) - same as regular DP
   - Space: O(m*n) - 2D table
   - Different perspective: destination to source

KEY INSIGHTS FOR INTERVIEWS:

1. Problem Recognition:
   - Grid traversal with optimization objective (minimize sum)
   - Similar structure to unique paths but with different recurrence
   
2. State Definition:
   - dp[i][j] = minimum path sum to reach (i,j)
   - Clear base cases and transitions
   
3. Recurrence Relation:
   - Current cell value + minimum of (top, left)
   - Always add current cell's value to the path sum
   
4. Space Optimization:
   - Same techniques as other grid DP problems
   - Only need previous row information
   
5. Base Cases:
   - First row: cumulative sum from left
   - First column: cumulative sum from top
   - Starting point: grid[0][0]

COMMON MISTAKES:
1. Forgetting to add current cell value to the sum
2. Wrong base case initialization
3. Using max instead of min in recurrence
4. Not handling single row/column cases properly
5. Integer overflow for very large grids/values

INTERVIEW DISCUSSION POINTS:

1. "How does this differ from unique paths?"
   - Optimization vs counting problem
   - Same structure but different recurrence relation
   
2. "What if we want maximum path sum?"
   - Change min to max in recurrence relation
   - Same algorithm structure
   
3. "What if we can move in all 4 directions?"
   - Need to avoid cycles, use visited array
   - Dijkstra's algorithm or BFS approach
   
4. "What if some cells are blocked?"
   - Combine with obstacles problem
   - Set blocked cells to infinity or skip them
   
5. "How to reconstruct the actual path?"
   - Store parent information during DP
   - Backtrack from destination to source

VARIATIONS TO CONSIDER:
1. Maximum path sum
2. Path sum with obstacles
3. Multiple paths (k shortest paths)
4. Path sum with different movement constraints
5. 3D grid path sum

REAL-WORLD APPLICATIONS:
1. Robot navigation with cost optimization
2. Game pathfinding with terrain costs
3. Network routing with link costs
4. Resource allocation optimization
5. Supply chain cost minimization

This problem teaches:
- Optimization in DP (min/max problems)
- Grid traversal patterns
- Space optimization techniques
- Base case handling in 2D DP
- Problem transformation (counting → optimization)
*/
