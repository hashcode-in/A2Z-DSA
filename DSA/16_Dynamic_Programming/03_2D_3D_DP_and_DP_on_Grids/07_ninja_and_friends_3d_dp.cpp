#include <bits/stdc++.h>
using namespace std;

/*
Problem: 3-d DP: Ninja and his friends (DP-13) / Cherry Pickup II
Link: https://leetcode.com/problems/cherry-pickup-ii/

Problem Statement:
You are given a rows x cols matrix grid representing a field of cherries where grid[i][j] represents 
the number of cherries that you can collect from the (i, j) cell.

You have two robots that can collect cherries for you:
- Robot #1 is located at the top-left corner (0, 0), and
- Robot #2 is located at the top-right corner (0, cols - 1).

Return the maximum number of cherries collection using both robots by following the rules below:
- From a cell (i, j), robots can move to cell (i + 1, j - 1), (i + 1, j), or (i + 1, j + 1).
- When any robot passes through a cell, it picks up all cherries in that cell.
- If both robots are in the same cell, only one of them takes the cherries.
- Both robots cannot move outside of the grid at any moment.
- Both robots should reach the bottom row in grid.

Example:
Input: grid = [[3,1,1],[2,5,1],[1,5,5],[2,1,1]]
Output: 24
Explanation: Path of robot #1 and #2 are described in color green and blue respectively.
Cherries taken by Robot #1, (3 + 2 + 5 + 2) = 12.
Cherries taken by Robot #2, (1 + 1 + 5 + 1) = 8.
Total of cherries: 12 + 8 = 20.

Key Insights:
1. This is a 3D DP problem with states (row, col1, col2)
2. Both robots move simultaneously from top to bottom
3. At each step, both robots can move in 3 directions each (9 combinations total)
4. If both robots are at same position, count cherries only once
5. Need to maximize total cherries collected by both robots
6. Can be solved using memoization or tabulation

Approaches:
1. Recursive (Exponential time)
2. Memoization (3D DP)
3. Tabulation (3D DP)
4. Space Optimized Tabulation (2D DP)

Time Complexity: O(rows * cols²) 
Space Complexity: O(rows * cols²) for 3D DP, O(cols²) for space optimized
*/

// Approach 1: Recursive Solution (TLE - for understanding)
// Time: O(9^rows), Space: O(rows) - recursion stack
int solveRecursive(vector<vector<int>>& grid, int i, int j1, int j2) {
    int rows = grid.size();
    int cols = grid[0].size();
    
    // Base case: out of bounds
    if (j1 < 0 || j1 >= cols || j2 < 0 || j2 >= cols) {
        return -1e9; // Invalid path
    }
    
    // Base case: reached last row
    if (i == rows - 1) {
        if (j1 == j2) {
            return grid[i][j1]; // Same cell, count once
        } else {
            return grid[i][j1] + grid[i][j2]; // Different cells
        }
    }
    
    // Current cherries
    int cherries = 0;
    if (j1 == j2) {
        cherries = grid[i][j1]; // Same cell, count once
    } else {
        cherries = grid[i][j1] + grid[i][j2]; // Different cells
    }
    
    // Try all 9 possible moves (3 for each robot)
    int maxCherries = -1e9;
    for (int dj1 = -1; dj1 <= 1; dj1++) {
        for (int dj2 = -1; dj2 <= 1; dj2++) {
            int result = solveRecursive(grid, i + 1, j1 + dj1, j2 + dj2);
            maxCherries = max(maxCherries, result);
        }
    }
    
    return cherries + maxCherries;
}

// Approach 2: Memoization (3D DP)
// Time: O(rows * cols²), Space: O(rows * cols²) + O(rows) recursion stack
int solveMemo(vector<vector<int>>& grid, int i, int j1, int j2, vector<vector<vector<int>>>& dp) {
    int rows = grid.size();
    int cols = grid[0].size();
    
    // Base case: out of bounds
    if (j1 < 0 || j1 >= cols || j2 < 0 || j2 >= cols) {
        return -1e9;
    }
    
    // Base case: reached last row
    if (i == rows - 1) {
        if (j1 == j2) {
            return grid[i][j1];
        } else {
            return grid[i][j1] + grid[i][j2];
        }
    }
    
    // Check if already computed
    if (dp[i][j1][j2] != -1) {
        return dp[i][j1][j2];
    }
    
    // Current cherries
    int cherries = 0;
    if (j1 == j2) {
        cherries = grid[i][j1];
    } else {
        cherries = grid[i][j1] + grid[i][j2];
    }
    
    // Try all 9 possible moves
    int maxCherries = -1e9;
    for (int dj1 = -1; dj1 <= 1; dj1++) {
        for (int dj2 = -1; dj2 <= 1; dj2++) {
            int result = solveMemo(grid, i + 1, j1 + dj1, j2 + dj2, dp);
            maxCherries = max(maxCherries, result);
        }
    }
    
    return dp[i][j1][j2] = cherries + maxCherries;
}

// Approach 3: Tabulation (3D DP)
// Time: O(rows * cols²), Space: O(rows * cols²)
int solveTabulation(vector<vector<int>>& grid) {
    int rows = grid.size();
    int cols = grid[0].size();
    
    // 3D DP table: dp[i][j1][j2] = max cherries from row i with robots at j1, j2
    vector<vector<vector<int>>> dp(rows, vector<vector<int>>(cols, vector<int>(cols, -1e9)));
    
    // Initialize last row
    for (int j1 = 0; j1 < cols; j1++) {
        for (int j2 = 0; j2 < cols; j2++) {
            if (j1 == j2) {
                dp[rows-1][j1][j2] = grid[rows-1][j1];
            } else {
                dp[rows-1][j1][j2] = grid[rows-1][j1] + grid[rows-1][j2];
            }
        }
    }
    
    // Fill dp table from bottom to top
    for (int i = rows - 2; i >= 0; i--) {
        for (int j1 = 0; j1 < cols; j1++) {
            for (int j2 = 0; j2 < cols; j2++) {
                // Current cherries
                int cherries = 0;
                if (j1 == j2) {
                    cherries = grid[i][j1];
                } else {
                    cherries = grid[i][j1] + grid[i][j2];
                }
                
                // Try all 9 possible moves
                int maxCherries = -1e9;
                for (int dj1 = -1; dj1 <= 1; dj1++) {
                    for (int dj2 = -1; dj2 <= 1; dj2++) {
                        int nj1 = j1 + dj1;
                        int nj2 = j2 + dj2;
                        
                        if (nj1 >= 0 && nj1 < cols && nj2 >= 0 && nj2 < cols) {
                            maxCherries = max(maxCherries, dp[i+1][nj1][nj2]);
                        }
                    }
                }
                
                dp[i][j1][j2] = cherries + maxCherries;
            }
        }
    }
    
    return dp[0][0][cols-1]; // Start: robot1 at (0,0), robot2 at (0,cols-1)
}

// Approach 4: Space Optimized Tabulation (2D DP)
// Time: O(rows * cols²), Space: O(cols²)
int solveSpaceOptimized(vector<vector<int>>& grid) {
    int rows = grid.size();
    int cols = grid[0].size();
    
    // 2D DP arrays: prev[j1][j2] and curr[j1][j2]
    vector<vector<int>> prev(cols, vector<int>(cols, -1e9));
    vector<vector<int>> curr(cols, vector<int>(cols, -1e9));
    
    // Initialize last row
    for (int j1 = 0; j1 < cols; j1++) {
        for (int j2 = 0; j2 < cols; j2++) {
            if (j1 == j2) {
                prev[j1][j2] = grid[rows-1][j1];
            } else {
                prev[j1][j2] = grid[rows-1][j1] + grid[rows-1][j2];
            }
        }
    }
    
    // Process from second last row to top
    for (int i = rows - 2; i >= 0; i--) {
        for (int j1 = 0; j1 < cols; j1++) {
            for (int j2 = 0; j2 < cols; j2++) {
                // Current cherries
                int cherries = 0;
                if (j1 == j2) {
                    cherries = grid[i][j1];
                } else {
                    cherries = grid[i][j1] + grid[i][j2];
                }
                
                // Try all 9 possible moves
                int maxCherries = -1e9;
                for (int dj1 = -1; dj1 <= 1; dj1++) {
                    for (int dj2 = -1; dj2 <= 1; dj2++) {
                        int nj1 = j1 + dj1;
                        int nj2 = j2 + dj2;
                        
                        if (nj1 >= 0 && nj1 < cols && nj2 >= 0 && nj2 < cols) {
                            maxCherries = max(maxCherries, prev[nj1][nj2]);
                        }
                    }
                }
                
                curr[j1][j2] = cherries + maxCherries;
            }
        }
        prev = curr;
    }
    
    return prev[0][cols-1]; // Start: robot1 at (0,0), robot2 at (0,cols-1)
}

// Alternative approach: Using different state representation
// Time: O(rows * cols²), Space: O(cols²)
int solveAlternative(vector<vector<int>>& grid) {
    int rows = grid.size();
    int cols = grid[0].size();
    
    // Use single 2D array with rolling technique
    vector<vector<int>> dp(cols, vector<int>(cols, -1e9));
    
    // Initialize first row
    dp[0][cols-1] = grid[0][0] + grid[0][cols-1];
    
    // Process each row
    for (int i = 1; i < rows; i++) {
        vector<vector<int>> newDp(cols, vector<int>(cols, -1e9));
        
        for (int j1 = 0; j1 < cols; j1++) {
            for (int j2 = 0; j2 < cols; j2++) {
                // Current cherries
                int cherries = grid[i][j1];
                if (j1 != j2) {
                    cherries += grid[i][j2];
                }
                
                // Try all previous positions
                for (int pj1 = j1 - 1; pj1 <= j1 + 1; pj1++) {
                    for (int pj2 = j2 - 1; pj2 <= j2 + 1; pj2++) {
                        if (pj1 >= 0 && pj1 < cols && pj2 >= 0 && pj2 < cols) {
                            if (dp[pj1][pj2] != -1e9) {
                                newDp[j1][j2] = max(newDp[j1][j2], dp[pj1][pj2] + cherries);
                            }
                        }
                    }
                }
            }
        }
        dp = newDp;
    }
    
    // Find maximum in last row
    int result = 0;
    for (int j1 = 0; j1 < cols; j1++) {
        for (int j2 = 0; j2 < cols; j2++) {
            result = max(result, dp[j1][j2]);
        }
    }
    
    return result;
}

// Main function
int cherryPickup(vector<vector<int>>& grid) {
    return solveSpaceOptimized(grid);
}

// Test function
void testNinjaAndFriends() {
    cout << "\n=== Testing Ninja and Friends 3D DP (DP-13) ===\n";
    
    // Test case 1: Basic 4x3 grid
    vector<vector<int>> grid1 = {{3,1,1},{2,5,1},{1,5,5},{2,1,1}};
    cout << "Test 1 - Grid: [[3,1,1],[2,5,1],[1,5,5],[2,1,1]]\n";
    cout << "Expected: 24, Got: " << cherryPickup(grid1) << "\n";
    
    // Test case 2: Single row
    vector<vector<int>> grid2 = {{1,0,0,0,0,0,1}};
    cout << "\nTest 2 - Single row: [[1,0,0,0,0,0,1]]\n";
    cout << "Expected: 2, Got: " << cherryPickup(grid2) << "\n";
    
    // Test case 3: Single column
    vector<vector<int>> grid3 = {{1},{1},{1}};
    cout << "\nTest 3 - Single column: [[1],[1],[1]]\n";
    cout << "Expected: 3, Got: " << cherryPickup(grid3) << "\n";
    
    // Test case 4: 2x2 grid
    vector<vector<int>> grid4 = {{1,1},{1,1}};
    cout << "\nTest 4 - 2x2 grid: [[1,1],[1,1]]\n";
    cout << "Expected: 4, Got: " << cherryPickup(grid4) << "\n";
    
    // Test case 5: Larger grid
    vector<vector<int>> grid5 = {{3,1,1,1},{2,5,1,1},{1,5,5,1},{2,1,1,1}};
    cout << "\nTest 5 - 4x4 grid: [[3,1,1,1],[2,5,1,1],[1,5,5,1],[2,1,1,1]]\n";
    cout << "Expected: 25, Got: " << cherryPickup(grid5) << "\n";
    
    // Test all approaches for verification
    vector<vector<int>> test = {{3,1,1},{2,5,1},{1,5,5},{2,1,1}};
    cout << "\n=== Comparing All Approaches ===\n";
    
    // Approach 1: Recursive (only for small inputs)
    cout << "Recursive: " << solveRecursive(test, 0, 0, test[0].size() - 1) << "\n";
    
    // Approach 2: Memoization
    vector<vector<vector<int>>> dp(test.size(), 
        vector<vector<int>>(test[0].size(), 
            vector<int>(test[0].size(), -1)));
    cout << "Memoization: " << solveMemo(test, 0, 0, test[0].size() - 1, dp) << "\n";
    
    // Approach 3: Tabulation
    cout << "Tabulation: " << solveTabulation(test) << "\n";
    
    // Approach 4: Space Optimized
    cout << "Space Optimized: " << solveSpaceOptimized(test) << "\n";
    
    // Approach 5: Alternative
    cout << "Alternative: " << solveAlternative(test) << "\n";
}

int main() {
    testNinjaAndFriends();
    return 0;
}

/*
Complexity Analysis:

1. Recursive Approach:
   - Time: O(9^rows) - exponential due to 9 choices at each step
   - Space: O(rows) - recursion stack depth
   - Not practical for large inputs

2. Memoization:
   - Time: O(rows * cols²) - each state computed once
   - Space: O(rows * cols²) + O(rows) - dp table + recursion stack
   - Good for understanding the problem structure

3. Tabulation:
   - Time: O(rows * cols²) - fill entire 3D dp table
   - Space: O(rows * cols²) - 3D dp table
   - Bottom-up approach, no recursion overhead

4. Space Optimized:
   - Time: O(rows * cols²) - same computation
   - Space: O(cols²) - only need previous row
   - Optimal space complexity

5. Alternative Approach:
   - Time: O(rows * cols²) - same computation pattern
   - Space: O(cols²) - single 2D array with rolling
   - Different perspective on the same problem

Key Insights for Interviews:

1. **3D State Space**: The key insight is that we need to track positions of both robots simultaneously
   - State: (row, col1, col2) where col1 and col2 are positions of robot1 and robot2

2. **Simultaneous Movement**: Both robots move together from top to bottom
   - At each step, both robots have 3 choices each (9 total combinations)

3. **Collision Handling**: When both robots are at same position, count cherries only once
   - if (j1 == j2) cherries = grid[i][j1] else cherries = grid[i][j1] + grid[i][j2]

4. **Boundary Conditions**: Robots cannot move outside the grid
   - Check bounds: 0 <= j1, j2 < cols

5. **Optimization**: Can reduce space from O(rows * cols²) to O(cols²)
   - Only need previous row to compute current row

Pattern Recognition:
- This is a multi-agent path optimization problem
- Extension of single-agent path problems to multiple agents
- Common in robotics and game theory problems
- Can be generalized to more than 2 agents

Interview Discussion Points:
1. Why we need 3D DP instead of solving two separate 2D problems
2. How to handle the collision case efficiently
3. Space optimization techniques for 3D DP
4. Extension to more robots or different movement patterns
5. Time-space trade-offs in different approaches

Common Variations:
1. More than 2 robots
2. Different starting/ending positions
3. Obstacles in the grid
4. Different movement patterns
5. Minimum cost instead of maximum cherries

State Transition Formula:
dp[i][j1][j2] = grid[i][j1] + (j1 != j2 ? grid[i][j2] : 0) + 
                max(dp[i+1][j1+dj1][j2+dj2]) for all valid dj1, dj2 in {-1, 0, 1}

This problem beautifully demonstrates how DP can handle complex multi-dimensional state spaces
and is excellent preparation for advanced DP problems in competitive programming and interviews.
*/
