/*
Problem: Grid Unique Paths (DP-8)
Platform: LeetCode 62, TakeUForward DP Series
Difficulty: Medium

PROBLEM STATEMENT:
There is a robot on an m x n grid. The robot is initially located at the top-left corner (i.e., grid[0][0]).
The robot tries to move to the bottom-right corner (i.e., grid[m - 1][n - 1]).
The robot can only move either down or right at any point in time.

Given the two integers m and n, return the number of possible unique paths that the robot can take to reach the bottom-right corner.

EXAMPLES:
Input: m = 3, n = 7
Output: 28

Input: m = 3, n = 2
Output: 3
Explanation: From the top-left corner, there are a total of 3 ways to reach the bottom-right corner:
1. Right -> Down -> Down
2. Down -> Down -> Right
3. Down -> Right -> Down

APPROACH & INTUITION:
This is a classic 2D DP problem on grids.

Key Insights:
1. Robot can only move right or down
2. To reach cell (i,j), robot must come from either (i-1,j) or (i,j-1)
3. Number of ways to reach (i,j) = ways to reach (i-1,j) + ways to reach (i,j-1)
4. Base cases: First row and first column have only 1 way to reach each cell

Mathematical Insight:
- To reach (m-1, n-1) from (0,0), we need exactly (m-1) down moves and (n-1) right moves
- Total moves = (m-1) + (n-1) = m+n-2
- This is a combinatorial problem: C(m+n-2, m-1) = C(m+n-2, n-1)

State Definition: dp[i][j] = number of unique paths to reach cell (i,j) from (0,0)
Recurrence: dp[i][j] = dp[i-1][j] + dp[i][j-1]
Base Cases: dp[0][j] = 1 for all j, dp[i][0] = 1 for all i
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // APPROACH 1: Recursive Solution (Top-Down)
    // Time: O(2^(m+n)), Space: O(m+n) - recursion stack
    int solveRecursive(int i, int j, int m, int n) {
        // Base case: reached destination
        if (i == m - 1 && j == n - 1) {
            return 1;
        }
        
        // Out of bounds
        if (i >= m || j >= n) {
            return 0;
        }
        
        // Move right and down
        int rightPaths = solveRecursive(i, j + 1, m, n);
        int downPaths = solveRecursive(i + 1, j, m, n);
        
        return rightPaths + downPaths;
    }
    
    // APPROACH 2: Memoization (Top-Down DP)
    // Time: O(m*n), Space: O(m*n) + O(m+n) recursion stack
    int solveMemoization(int i, int j, int m, int n, vector<vector<int>>& memo) {
        // Base case: reached destination
        if (i == m - 1 && j == n - 1) {
            return 1;
        }
        
        // Out of bounds
        if (i >= m || j >= n) {
            return 0;
        }
        
        // Check if already computed
        if (memo[i][j] != -1) {
            return memo[i][j];
        }
        
        // Move right and down
        int rightPaths = solveMemoization(i, j + 1, m, n, memo);
        int downPaths = solveMemoization(i + 1, j, m, n, memo);
        
        return memo[i][j] = rightPaths + downPaths;
    }
    
    // APPROACH 3: Tabulation (Bottom-Up DP)
    // Time: O(m*n), Space: O(m*n)
    int solveTabulation(int m, int n) {
        // dp[i][j] = number of paths to reach (i,j) from (0,0)
        vector<vector<int>> dp(m, vector<int>(n, 0));
        
        // Base cases: First row and first column
        for (int i = 0; i < m; i++) {
            dp[i][0] = 1; // Only one way to reach any cell in first column
        }
        for (int j = 0; j < n; j++) {
            dp[0][j] = 1; // Only one way to reach any cell in first row
        }
        
        // Fill the DP table
        for (int i = 1; i < m; i++) {
            for (int j = 1; j < n; j++) {
                dp[i][j] = dp[i-1][j] + dp[i][j-1];
            }
        }
        
        return dp[m-1][n-1];
    }
    
    // APPROACH 4: Space Optimized Tabulation (1D Array)
    // Time: O(m*n), Space: O(n)
    int solveSpaceOptimized(int m, int n) {
        // Only need previous row to compute current row
        vector<int> prev(n, 1); // First row initialized to 1
        
        for (int i = 1; i < m; i++) {
            vector<int> curr(n, 0);
            curr[0] = 1; // First column is always 1
            
            for (int j = 1; j < n; j++) {
                curr[j] = prev[j] + curr[j-1]; // from top + from left
            }
            prev = curr;
        }
        
        return prev[n-1];
    }
    
    // APPROACH 5: Further Space Optimized (In-place)
    // Time: O(m*n), Space: O(n)
    int solveSpaceOptimizedInPlace(int m, int n) {
        vector<int> dp(n, 1); // Initialize first row to 1
        
        for (int i = 1; i < m; i++) {
            for (int j = 1; j < n; j++) {
                dp[j] = dp[j] + dp[j-1]; // dp[j] is from top, dp[j-1] is from left
            }
        }
        
        return dp[n-1];
    }
    
    // APPROACH 6: Mathematical Solution (Combinatorics)
    // Time: O(min(m,n)), Space: O(1)
    int solveMathematical(int m, int n) {
        // We need to choose (m-1) positions for down moves out of (m+n-2) total moves
        // This is C(m+n-2, m-1) = C(m+n-2, n-1)
        
        int totalMoves = m + n - 2;
        int downMoves = m - 1;
        
        // Calculate C(totalMoves, downMoves) = totalMoves! / (downMoves! * (totalMoves-downMoves)!)
        // To avoid overflow, calculate iteratively
        
        long long result = 1;
        
        // Use the smaller of downMoves and (totalMoves - downMoves) for efficiency
        if (downMoves > totalMoves - downMoves) {
            downMoves = totalMoves - downMoves;
        }
        
        for (int i = 0; i < downMoves; i++) {
            result = result * (totalMoves - i) / (i + 1);
        }
        
        return (int)result;
    }
    
    // APPROACH 7: Alternative DP (Bottom-Right to Top-Left)
    // Time: O(m*n), Space: O(m*n)
    int solveAlternativeDP(int m, int n) {
        // dp[i][j] = number of paths from (i,j) to (m-1,n-1)
        vector<vector<int>> dp(m, vector<int>(n, 0));
        
        // Base case: destination
        dp[m-1][n-1] = 1;
        
        // Fill last row and last column
        for (int i = m-2; i >= 0; i--) {
            dp[i][n-1] = 1; // Can only go down
        }
        for (int j = n-2; j >= 0; j--) {
            dp[m-1][j] = 1; // Can only go right
        }
        
        // Fill the rest of the table
        for (int i = m-2; i >= 0; i--) {
            for (int j = n-2; j >= 0; j--) {
                dp[i][j] = dp[i+1][j] + dp[i][j+1]; // down + right
            }
        }
        
        return dp[0][0];
    }
    
    // Main function to solve the problem
    int uniquePaths(int m, int n) {
        return solveMathematical(m, n); // Most efficient approach
    }
};

// Test function
void testUniquePaths() {
    Solution sol;
    
    // Test Case 1
    cout << "Test 1 (3x7) - Expected: 28, Got: " << sol.uniquePaths(3, 7) << endl;
    
    // Test Case 2
    cout << "Test 2 (3x2) - Expected: 3, Got: " << sol.uniquePaths(3, 2) << endl;
    
    // Test Case 3: Single cell
    cout << "Test 3 (1x1) - Expected: 1, Got: " << sol.uniquePaths(1, 1) << endl;
    
    // Test Case 4: Single row
    cout << "Test 4 (1x10) - Expected: 1, Got: " << sol.uniquePaths(1, 10) << endl;
    
    // Test Case 5: Single column
    cout << "Test 5 (10x1) - Expected: 1, Got: " << sol.uniquePaths(10, 1) << endl;
    
    // Test Case 6: Square grid
    cout << "Test 6 (4x4) - Expected: 20, Got: " << sol.uniquePaths(4, 4) << endl;
    
    // Performance comparison for different approaches
    int m = 20, n = 20;
    
    auto start = chrono::high_resolution_clock::now();
    int result1 = sol.solveTabulation(m, n);
    auto end = chrono::high_resolution_clock::now();
    auto duration1 = chrono::duration_cast<chrono::microseconds>(end - start);
    
    start = chrono::high_resolution_clock::now();
    int result2 = sol.solveSpaceOptimizedInPlace(m, n);
    end = chrono::high_resolution_clock::now();
    auto duration2 = chrono::duration_cast<chrono::microseconds>(end - start);
    
    start = chrono::high_resolution_clock::now();
    int result3 = sol.solveMathematical(m, n);
    end = chrono::high_resolution_clock::now();
    auto duration3 = chrono::duration_cast<chrono::microseconds>(end - start);
    
    cout << "\nPerformance Comparison (20x20 grid):" << endl;
    cout << "Tabulation: " << result1 << " (Time: " << duration1.count() << " μs)" << endl;
    cout << "Space Optimized: " << result2 << " (Time: " << duration2.count() << " μs)" << endl;
    cout << "Mathematical: " << result3 << " (Time: " << duration3.count() << " μs)" << endl;
    
    // Verify mathematical formula with manual calculation
    cout << "\nVerification for 3x3 grid:" << endl;
    cout << "DP Result: " << sol.solveTabulation(3, 3) << endl;
    cout << "Mathematical Result: " << sol.solveMathematical(3, 3) << endl;
    cout << "Manual: C(4,2) = 4!/(2!*2!) = 24/4 = 6" << endl;
}

int main() {
    testUniquePaths();
    return 0;
}

/*
COMPLEXITY ANALYSIS:

1. Recursive Solution:
   - Time: O(2^(m+n)) - each cell has 2 choices, exponential paths
   - Space: O(m+n) - maximum recursion depth
   - Issues: Exponential time, many overlapping subproblems

2. Memoization:
   - Time: O(m*n) - each cell computed once
   - Space: O(m*n) + O(m+n) - DP table + recursion stack
   - Optimization: Eliminates repeated subproblems

3. Tabulation:
   - Time: O(m*n) - fill entire DP table
   - Space: O(m*n) - 2D DP table
   - Benefits: Iterative, no recursion overhead

4. Space Optimized (1D):
   - Time: O(m*n) - same time complexity
   - Space: O(n) - only need previous row
   - Key insight: current cell depends only on top and left cells

5. Space Optimized In-place:
   - Time: O(m*n) - same time complexity
   - Space: O(n) - single array, update in-place
   - Most space-efficient DP approach

6. Mathematical Solution:
   - Time: O(min(m,n)) - calculate combination
   - Space: O(1) - constant space
   - Best approach: Direct formula, no DP needed

7. Alternative DP:
   - Time: O(m*n) - same as regular DP
   - Space: O(m*n) - 2D table
   - Different perspective: destination to source

KEY INSIGHTS FOR INTERVIEWS:

1. Problem Recognition:
   - Grid traversal with constraints (only right/down)
   - Counting paths → DP or combinatorics
   
2. State Definition:
   - dp[i][j] = number of ways to reach (i,j)
   - Clear base cases and transitions
   
3. Space Optimization:
   - Identify dependencies: only need previous row
   - In-place updates when possible
   
4. Mathematical Insight:
   - Recognize combinatorial nature
   - C(m+n-2, m-1) direct formula
   
5. Multiple Approaches:
   - Show progression from naive to optimal
   - Discuss trade-offs between approaches

COMMON MISTAKES:
1. Wrong base case initialization
2. Incorrect boundary handling
3. Off-by-one errors in indexing
4. Integer overflow in mathematical approach
5. Not recognizing the combinatorial pattern

INTERVIEW DISCUSSION POINTS:

1. "How would you optimize space?"
   - Show progression from O(mn) to O(n) to O(1)
   
2. "What if we could move in all 4 directions?"
   - Would need visited array, BFS/DFS, different problem
   
3. "What if some cells are blocked?"
   - Next problem: Unique Paths II
   
4. "Can you solve without DP?"
   - Mathematical approach using combinations
   
5. "How to handle very large grids?"
   - Mathematical approach to avoid time/space issues
   - Consider modular arithmetic for very large results

This problem teaches:
- 2D DP fundamentals
- Space optimization techniques
- Combinatorial thinking
- Multiple solution approaches
- Grid traversal patterns
*/
