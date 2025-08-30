#include <bits/stdc++.h>
using namespace std;

/*
Problem: Minimum path sum in Triangular Grid (DP-11)
Link: https://leetcode.com/problems/triangle/

Problem Statement:
Given a triangle array, return the minimum path sum from top to bottom.
For each step, you may move to an adjacent number of the row below. More formally, 
if you are on index i on the current row, you may move to either index i or index i + 1 on the next row.

Example:
Input: triangle = [[2],[3,4],[6,5,7],[4,1,8,3]]
Output: 11
Explanation: The triangle looks like:
   2
  3 4
 6 5 7
4 1 8 3
The minimum path sum from top to bottom is 2 + 3 + 5 + 1 = 11.

Key Insights:
1. This is a classic DP problem on triangular grids
2. At each position (i,j), we can come from (i-1,j-1) or (i-1,j)
3. We need to find minimum path sum from top to any position in bottom row
4. Can be solved using top-down or bottom-up approach
5. Space can be optimized from O(n²) to O(n)

Approaches:
1. Recursive (Exponential time)
2. Memoization (Top-down DP)
3. Tabulation (Bottom-up DP)
4. Space Optimized Tabulation
5. In-place modification
6. Bottom-up approach (more intuitive)

Time Complexity: O(n²) where n is number of rows
Space Complexity: O(n²) for tabulation, O(n) for space optimized
*/

// Approach 1: Recursive Solution (TLE - for understanding)
// Time: O(2^n), Space: O(n) - recursion stack
int solveRecursive(vector<vector<int>>& triangle, int i, int j) {
    // Base case: reached last row
    if (i == triangle.size() - 1) {
        return triangle[i][j];
    }
    
    // Try both possible moves: down and diagonal
    int down = triangle[i][j] + solveRecursive(triangle, i + 1, j);
    int diagonal = triangle[i][j] + solveRecursive(triangle, i + 1, j + 1);
    
    return min(down, diagonal);
}

// Approach 2: Memoization (Top-down DP)
// Time: O(n²), Space: O(n²) + O(n) recursion stack
int solveMemo(vector<vector<int>>& triangle, int i, int j, vector<vector<int>>& dp) {
    // Base case
    if (i == triangle.size() - 1) {
        return triangle[i][j];
    }
    
    // Check if already computed
    if (dp[i][j] != -1) {
        return dp[i][j];
    }
    
    // Compute and store result
    int down = triangle[i][j] + solveMemo(triangle, i + 1, j, dp);
    int diagonal = triangle[i][j] + solveMemo(triangle, i + 1, j + 1, dp);
    
    return dp[i][j] = min(down, diagonal);
}

// Approach 3: Tabulation (Bottom-up DP)
// Time: O(n²), Space: O(n²)
int solveTabulation(vector<vector<int>>& triangle) {
    int n = triangle.size();
    vector<vector<int>> dp(n, vector<int>(n, 0));
    
    // Initialize last row
    for (int j = 0; j < n; j++) {
        dp[n-1][j] = triangle[n-1][j];
    }
    
    // Fill dp table from bottom to top
    for (int i = n - 2; i >= 0; i--) {
        for (int j = i; j >= 0; j--) {
            int down = triangle[i][j] + dp[i+1][j];
            int diagonal = triangle[i][j] + dp[i+1][j+1];
            dp[i][j] = min(down, diagonal);
        }
    }
    
    return dp[0][0];
}

// Approach 4: Space Optimized Tabulation
// Time: O(n²), Space: O(n)
int solveSpaceOptimized(vector<vector<int>>& triangle) {
    int n = triangle.size();
    vector<int> front(n, 0), curr(n, 0);
    
    // Initialize with last row
    for (int j = 0; j < n; j++) {
        front[j] = triangle[n-1][j];
    }
    
    // Process from second last row to top
    for (int i = n - 2; i >= 0; i--) {
        for (int j = i; j >= 0; j--) {
            int down = triangle[i][j] + front[j];
            int diagonal = triangle[i][j] + front[j+1];
            curr[j] = min(down, diagonal);
        }
        front = curr;
    }
    
    return front[0];
}

// Approach 5: In-place modification (Most space efficient)
// Time: O(n²), Space: O(1)
int solveInPlace(vector<vector<int>>& triangle) {
    int n = triangle.size();
    
    // Process from second last row to top
    for (int i = n - 2; i >= 0; i--) {
        for (int j = 0; j <= i; j++) {
            triangle[i][j] += min(triangle[i+1][j], triangle[i+1][j+1]);
        }
    }
    
    return triangle[0][0];
}

// Approach 6: Bottom-up with single array (Alternative space optimization)
// Time: O(n²), Space: O(n)
int solveBottomUp(vector<vector<int>>& triangle) {
    int n = triangle.size();
    vector<int> dp = triangle[n-1]; // Start with last row
    
    // Process from second last row to top
    for (int i = n - 2; i >= 0; i--) {
        for (int j = 0; j <= i; j++) {
            dp[j] = triangle[i][j] + min(dp[j], dp[j+1]);
        }
    }
    
    return dp[0];
}

// Main function to demonstrate all approaches
int minimumTotal(vector<vector<int>>& triangle) {
    return solveBottomUp(triangle);
}

// Test function
void testTriangleMinimumPath() {
    cout << "\n=== Testing Triangle Minimum Path Sum (DP-11) ===\n";
    
    // Test case 1: Basic triangle
    vector<vector<int>> triangle1 = {{2},{3,4},{6,5,7},{4,1,8,3}};
    cout << "Test 1 - Triangle: [[2],[3,4],[6,5,7],[4,1,8,3]]\n";
    cout << "Expected: 11, Got: " << minimumTotal(triangle1) << "\n";
    
    // Test case 2: Single element
    vector<vector<int>> triangle2 = {{-10}};
    cout << "\nTest 2 - Single element: [[-10]]\n";
    cout << "Expected: -10, Got: " << minimumTotal(triangle2) << "\n";
    
    // Test case 3: Two rows
    vector<vector<int>> triangle3 = {{1},{2,3}};
    cout << "\nTest 3 - Two rows: [[1],[2,3]]\n";
    cout << "Expected: 3, Got: " << minimumTotal(triangle3) << "\n";
    
    // Test case 4: Negative numbers
    vector<vector<int>> triangle4 = {{-1},{2,3},{1,-1,-3}};
    cout << "\nTest 4 - With negatives: [[-1],[2,3],[1,-1,-3]]\n";
    cout << "Expected: -1, Got: " << minimumTotal(triangle4) << "\n";
    
    // Test all approaches for verification
    vector<vector<int>> test = {{2},{3,4},{6,5,7},{4,1,8,3}};
    cout << "\n=== Comparing All Approaches ===\n";
    
    // Approach 1: Recursive
    cout << "Recursive: " << solveRecursive(test, 0, 0) << "\n";
    
    // Approach 2: Memoization
    vector<vector<int>> dp(test.size(), vector<int>(test.size(), -1));
    cout << "Memoization: " << solveMemo(test, 0, 0, dp) << "\n";
    
    // Approach 3: Tabulation
    cout << "Tabulation: " << solveTabulation(test) << "\n";
    
    // Approach 4: Space Optimized
    cout << "Space Optimized: " << solveSpaceOptimized(test) << "\n";
    
    // Approach 5: In-place (Note: this modifies the input)
    vector<vector<int>> testCopy = test;
    cout << "In-place: " << solveInPlace(testCopy) << "\n";
    
    // Approach 6: Bottom-up
    cout << "Bottom-up: " << solveBottomUp(test) << "\n";
}

int main() {
    testTriangleMinimumPath();
    return 0;
}

/*
Complexity Analysis:

1. Recursive Approach:
   - Time: O(2^n) - exponential due to overlapping subproblems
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

6. Bottom-up Single Array:
   - Time: O(n²) - same computation
   - Space: O(n) - single array
   - Clean and efficient implementation

Key Insights for Interviews:
1. Triangle DP problems often have optimal substructure
2. Can move from (i,j) to (i+1,j) or (i+1,j+1)
3. Bottom-up approach is often more intuitive
4. Space optimization is crucial for large triangles
5. In-place modification saves space but changes input

Pattern Recognition:
- This is a path optimization problem on triangular grid
- Similar to other grid DP problems but with triangular structure
- Can be extended to other triangular grid problems
- Bottom-up approach eliminates need for boundary checks

Interview Discussion Points:
1. Why bottom-up approach is preferred here
2. How to handle triangular indexing
3. Space optimization techniques
4. Trade-offs between different approaches
5. Extension to other triangular grid problems
*/
