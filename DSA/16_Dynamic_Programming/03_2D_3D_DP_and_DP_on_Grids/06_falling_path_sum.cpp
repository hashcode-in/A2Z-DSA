#include <bits/stdc++.h>
using namespace std;

/*
Problem: Minimum/Maximum Falling Path Sum (DP-12)
Link: https://leetcode.com/problems/minimum-falling-path-sum/

Problem Statement:
Given an n x n array of integers matrix, return the minimum sum of any falling path through matrix.
A falling path starts at any element in the first row and chooses the element in the next row that is 
either directly below or diagonally left/right. Specifically, the next element from position (row, col) 
will be (row + 1, col - 1), (row + 1, col), or (row + 1, col + 1).

Example:
Input: matrix = [[2,1,3],[6,5,4],[7,8,9]]
Output: 13
Explanation: There are two falling paths with a minimum sum as shown:
[1,5,7] = 13 or [1,4,8] = 13

Key Insights:
1. This is a classic DP problem on 2D grids with diagonal movement
2. At each position (i,j), we can come from (i-1,j-1), (i-1,j), or (i-1,j+1)
3. We need to find minimum path sum from any position in first row to any position in last row
4. Need to handle boundary conditions for leftmost and rightmost columns
5. Can be solved using top-down or bottom-up approach
6. Space can be optimized from O(n²) to O(n)

Approaches:
1. Recursive (Exponential time)
2. Memoization (Top-down DP)
3. Tabulation (Bottom-up DP)
4. Space Optimized Tabulation
5. In-place modification
6. Maximum falling path sum variant

Time Complexity: O(n²) where n is size of matrix
Space Complexity: O(n²) for tabulation, O(n) for space optimized
*/

// Approach 1: Recursive Solution (TLE - for understanding)
// Time: O(3^n), Space: O(n) - recursion stack
int solveRecursive(vector<vector<int>>& matrix, int i, int j) {
    int n = matrix.size();
    
    // Base case: reached last row
    if (i == n - 1) {
        return matrix[i][j];
    }
    
    // Try all three possible moves: down-left, down, down-right
    int down = matrix[i][j] + solveRecursive(matrix, i + 1, j);
    
    int downLeft = INT_MAX;
    if (j - 1 >= 0) {
        downLeft = matrix[i][j] + solveRecursive(matrix, i + 1, j - 1);
    }
    
    int downRight = INT_MAX;
    if (j + 1 < n) {
        downRight = matrix[i][j] + solveRecursive(matrix, i + 1, j + 1);
    }
    
    return min({down, downLeft, downRight});
}

// Approach 2: Memoization (Top-down DP)
// Time: O(n²), Space: O(n²) + O(n) recursion stack
int solveMemo(vector<vector<int>>& matrix, int i, int j, vector<vector<int>>& dp) {
    int n = matrix.size();
    
    // Base case
    if (i == n - 1) {
        return matrix[i][j];
    }
    
    // Check if already computed
    if (dp[i][j] != -1) {
        return dp[i][j];
    }
    
    // Try all three possible moves
    int down = matrix[i][j] + solveMemo(matrix, i + 1, j, dp);
    
    int downLeft = INT_MAX;
    if (j - 1 >= 0) {
        downLeft = matrix[i][j] + solveMemo(matrix, i + 1, j - 1, dp);
    }
    
    int downRight = INT_MAX;
    if (j + 1 < n) {
        downRight = matrix[i][j] + solveMemo(matrix, i + 1, j + 1, dp);
    }
    
    return dp[i][j] = min({down, downLeft, downRight});
}

// Approach 3: Tabulation (Bottom-up DP)
// Time: O(n²), Space: O(n²)
int solveTabulation(vector<vector<int>>& matrix) {
    int n = matrix.size();
    vector<vector<int>> dp(n, vector<int>(n, 0));
    
    // Initialize last row
    for (int j = 0; j < n; j++) {
        dp[n-1][j] = matrix[n-1][j];
    }
    
    // Fill dp table from bottom to top
    for (int i = n - 2; i >= 0; i--) {
        for (int j = 0; j < n; j++) {
            // Down
            int down = matrix[i][j] + dp[i+1][j];
            
            // Down-left
            int downLeft = INT_MAX;
            if (j - 1 >= 0) {
                downLeft = matrix[i][j] + dp[i+1][j-1];
            }
            
            // Down-right
            int downRight = INT_MAX;
            if (j + 1 < n) {
                downRight = matrix[i][j] + dp[i+1][j+1];
            }
            
            dp[i][j] = min({down, downLeft, downRight});
        }
    }
    
    // Find minimum from first row
    int result = dp[0][0];
    for (int j = 1; j < n; j++) {
        result = min(result, dp[0][j]);
    }
    
    return result;
}

// Approach 4: Space Optimized Tabulation
// Time: O(n²), Space: O(n)
int solveSpaceOptimized(vector<vector<int>>& matrix) {
    int n = matrix.size();
    vector<int> prev(n, 0), curr(n, 0);
    
    // Initialize with last row
    for (int j = 0; j < n; j++) {
        prev[j] = matrix[n-1][j];
    }
    
    // Process from second last row to top
    for (int i = n - 2; i >= 0; i--) {
        for (int j = 0; j < n; j++) {
            // Down
            int down = matrix[i][j] + prev[j];
            
            // Down-left
            int downLeft = INT_MAX;
            if (j - 1 >= 0) {
                downLeft = matrix[i][j] + prev[j-1];
            }
            
            // Down-right
            int downRight = INT_MAX;
            if (j + 1 < n) {
                downRight = matrix[i][j] + prev[j+1];
            }
            
            curr[j] = min({down, downLeft, downRight});
        }
        prev = curr;
    }
    
    // Find minimum from first row
    int result = prev[0];
    for (int j = 1; j < n; j++) {
        result = min(result, prev[j]);
    }
    
    return result;
}

// Approach 5: In-place modification (Most space efficient)
// Time: O(n²), Space: O(1)
int solveInPlace(vector<vector<int>>& matrix) {
    int n = matrix.size();
    
    // Process from second row to last
    for (int i = 1; i < n; i++) {
        for (int j = 0; j < n; j++) {
            // Down (from directly above)
            int down = matrix[i-1][j];
            
            // Down-left (from top-right)
            int downLeft = INT_MAX;
            if (j + 1 < n) {
                downLeft = matrix[i-1][j+1];
            }
            
            // Down-right (from top-left)
            int downRight = INT_MAX;
            if (j - 1 >= 0) {
                downRight = matrix[i-1][j-1];
            }
            
            matrix[i][j] += min({down, downLeft, downRight});
        }
    }
    
    // Find minimum from last row
    int result = matrix[n-1][0];
    for (int j = 1; j < n; j++) {
        result = min(result, matrix[n-1][j]);
    }
    
    return result;
}

// Approach 6: Maximum Falling Path Sum (Variant)
// Time: O(n²), Space: O(n)
int solveMaximumFallingPath(vector<vector<int>>& matrix) {
    int n = matrix.size();
    vector<int> prev(n, 0), curr(n, 0);
    
    // Initialize with first row (for maximum, we start from top)
    for (int j = 0; j < n; j++) {
        prev[j] = matrix[0][j];
    }
    
    // Process from second row to last
    for (int i = 1; i < n; i++) {
        for (int j = 0; j < n; j++) {
            // Down
            int down = matrix[i][j] + prev[j];
            
            // Down-left
            int downLeft = INT_MIN;
            if (j - 1 >= 0) {
                downLeft = matrix[i][j] + prev[j-1];
            }
            
            // Down-right
            int downRight = INT_MIN;
            if (j + 1 < n) {
                downRight = matrix[i][j] + prev[j+1];
            }
            
            curr[j] = max({down, downLeft, downRight});
        }
        prev = curr;
    }
    
    // Find maximum from last row
    int result = prev[0];
    for (int j = 1; j < n; j++) {
        result = max(result, prev[j]);
    }
    
    return result;
}

// Main function for minimum falling path sum
int minFallingPathSum(vector<vector<int>>& matrix) {
    return solveSpaceOptimized(matrix);
}

// Main function for maximum falling path sum
int maxFallingPathSum(vector<vector<int>>& matrix) {
    return solveMaximumFallingPath(matrix);
}

// Test function
void testFallingPathSum() {
    cout << "\n=== Testing Falling Path Sum (DP-12) ===\n";
    
    // Test case 1: Basic 3x3 matrix
    vector<vector<int>> matrix1 = {{2,1,3},{6,5,4},{7,8,9}};
    cout << "Test 1 - Matrix: [[2,1,3],[6,5,4],[7,8,9]]\n";
    cout << "Minimum Path Sum - Expected: 13, Got: " << minFallingPathSum(matrix1) << "\n";
    cout << "Maximum Path Sum - Expected: 23, Got: " << maxFallingPathSum(matrix1) << "\n";
    
    // Test case 2: Single element
    vector<vector<int>> matrix2 = {{-19}};
    cout << "\nTest 2 - Single element: [[-19]]\n";
    cout << "Minimum Path Sum - Expected: -19, Got: " << minFallingPathSum(matrix2) << "\n";
    cout << "Maximum Path Sum - Expected: -19, Got: " << maxFallingPathSum(matrix2) << "\n";
    
    // Test case 3: 2x2 matrix
    vector<vector<int>> matrix3 = {{-48,100},{-42,70}};
    cout << "\nTest 3 - 2x2 matrix: [[-48,100],[-42,70]]\n";
    cout << "Minimum Path Sum - Expected: -90, Got: " << minFallingPathSum(matrix3) << "\n";
    cout << "Maximum Path Sum - Expected: 170, Got: " << maxFallingPathSum(matrix3) << "\n";
    
    // Test case 4: All negative numbers
    vector<vector<int>> matrix4 = {{-1,-2,-3},{-4,-5,-6},{-7,-8,-9}};
    cout << "\nTest 4 - All negatives: [[-1,-2,-3],[-4,-5,-6],[-7,-8,-9]]\n";
    cout << "Minimum Path Sum - Expected: -12, Got: " << minFallingPathSum(matrix4) << "\n";
    cout << "Maximum Path Sum - Expected: -12, Got: " << maxFallingPathSum(matrix4) << "\n";
    
    // Test all approaches for verification
    vector<vector<int>> test = {{2,1,3},{6,5,4},{7,8,9}};
    cout << "\n=== Comparing All Approaches (Minimum) ===\n";
    
    // Approach 1: Recursive (only for small inputs)
    cout << "Recursive: " << solveRecursive(test, 0, 1) << "\n"; // Start from (0,1) which gives optimal
    
    // Approach 2: Memoization
    vector<vector<int>> dp(test.size(), vector<int>(test.size(), -1));
    int minResult = INT_MAX;
    for (int j = 0; j < test.size(); j++) {
        minResult = min(minResult, solveMemo(test, 0, j, dp));
        // Reset dp for next starting position
        for (int i = 0; i < test.size(); i++) {
            for (int k = 0; k < test.size(); k++) {
                dp[i][k] = -1;
            }
        }
    }
    cout << "Memoization: " << minResult << "\n";
    
    // Approach 3: Tabulation
    cout << "Tabulation: " << solveTabulation(test) << "\n";
    
    // Approach 4: Space Optimized
    cout << "Space Optimized: " << solveSpaceOptimized(test) << "\n";
    
    // Approach 5: In-place (Note: this modifies the input)
    vector<vector<int>> testCopy = test;
    cout << "In-place: " << solveInPlace(testCopy) << "\n";
}

int main() {
    testFallingPathSum();
    return 0;
}

/*
Complexity Analysis:

1. Recursive Approach:
   - Time: O(3^n) - exponential due to three choices at each step
   - Space: O(n) - recursion stack depth
   - Not practical for large inputs

2. Memoization:
   - Time: O(n²) - each state computed once
   - Space: O(n²) + O(n) - dp table + recursion stack
   - Good for understanding top-down approach

3. Tabulation:
   - Time: O(n²) - fill entire dp table
   - Space: O(n²) - dp table
   - Bottom-up approach, no recursion overhead

4. Space Optimized:
   - Time: O(n²) - same computation
   - Space: O(n) - only need previous row
   - Optimal space complexity

5. In-place:
   - Time: O(n²) - same computation
   - Space: O(1) - modify input array
   - Most space efficient but modifies input

6. Maximum Variant:
   - Time: O(n²) - same computation pattern
   - Space: O(n) - single array approach
   - Shows flexibility of the approach

Key Insights for Interviews:
1. Falling path problems involve diagonal movement constraints
2. Need to handle boundary conditions carefully
3. Can start from any position in first row
4. Bottom-up approach avoids boundary checking complexity
5. Easy to modify for maximum instead of minimum

Pattern Recognition:
- This is a path optimization problem with diagonal movement
- Similar to triangle problem but with different movement rules
- Can be extended to rectangular grids with obstacles
- Common in matrix traversal problems

Interview Discussion Points:
1. How to handle boundary conditions for diagonal movement
2. Why we need to check all starting positions in first row
3. Space optimization techniques and trade-offs
4. Difference between this and triangle problem
5. Extension to maximum falling path sum
6. Handling edge cases (single element, single row/column)

Common Variations:
1. Maximum falling path sum
2. Falling path with obstacles
3. Falling path in rectangular matrix
4. Falling path with limited moves
5. Falling path with different movement rules

State Transition:
dp[i][j] = matrix[i][j] + min(dp[i+1][j-1], dp[i+1][j], dp[i+1][j+1])
(with appropriate boundary checks)
*/
