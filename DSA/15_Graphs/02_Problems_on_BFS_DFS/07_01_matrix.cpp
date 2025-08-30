/*
PROBLEM: 0/1 Matrix (Distance Matrix)
DIFFICULTY: Medium
COMPANIES: Google, Amazon, Microsoft, Facebook, Bloomberg
LEETCODE: https://leetcode.com/problems/01-matrix/

PROBLEM STATEMENT:
Given an m x n binary matrix mat, return the distance of the nearest 0 for each cell.

The distance between two adjacent cells is 1.

Example 1:
Input: mat = [[0,0,0],[0,1,0],[0,0,0]]
Output: [[0,0,0],[0,1,0],[0,0,0]]
Explanation: The closest 0 for each 1 is just itself.

Example 2:
Input: mat = [[0,0,0],[0,1,0],[1,1,1]]
Output: [[0,0,0],[0,1,0],[1,2,1]]
Explanation: For the cell at (2,0), the closest 0 is at (1,0) with distance 1.
For the cell at (2,1), the closest 0 is at (0,1) or (1,1) with distance 1.
For the cell at (2,2), the closest 0 is at (0,2) with distance 2.

APPROACH & INTUITION:
This problem is best solved using a multi-source BFS approach:
1. Instead of starting BFS from each cell containing '1', we start from all cells containing '0'
2. Use a queue to perform BFS level by level
3. For each level, increase the distance by 1
4. Update the distance matrix as we go

TIME COMPLEXITY: O(m × n) where m and n are the dimensions of the matrix
SPACE COMPLEXITY: O(m × n) for the queue and distance matrix

SDE II INTERVIEW FOCUS:
- Multi-source BFS technique
- Handling edge cases
- Time and space complexity analysis
- Problem variations and optimizations

VARIATIONS:
1. What if we need to find distance to the nearest 1 instead of 0?
2. What if we need to find shortest paths considering obstacles?
3. What if different cells have different weights/costs?
*/

#include <bits/stdc++.h>
using namespace std;

class ZeroOneMatrix {
public:
    // APPROACH 1: Multi-source BFS (Starting from all zeros)
    static vector<vector<int>> updateMatrix(vector<vector<int>>& mat) {
        if (mat.empty() || mat[0].empty()) return {};
        
        int m = mat.size(), n = mat[0].size();
        vector<vector<int>> dist(m, vector<int>(n, INT_MAX));
        queue<pair<int, int>> q;
        
        // First pass: find all 0s and add them to the queue
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (mat[i][j] == 0) {
                    dist[i][j] = 0;
                    q.push({i, j});
                }
            }
        }
        
        // Direction arrays for 4-directional movement
        int dx[] = {-1, 1, 0, 0};
        int dy[] = {0, 0, -1, 1};
        
        // BFS from all 0s simultaneously
        while (!q.empty()) {
            auto [x, y] = q.front();
            q.pop();
            
            // Check all 4 directions
            for (int i = 0; i < 4; i++) {
                int nx = x + dx[i];
                int ny = y + dy[i];
                
                // If new position is valid and has a greater distance
                if (nx >= 0 && nx < m && ny >= 0 && ny < n && dist[nx][ny] > dist[x][y] + 1) {
                    dist[nx][ny] = dist[x][y] + 1;
                    q.push({nx, ny});
                }
            }
        }
        
        return dist;
    }
    
    // APPROACH 2: Dynamic Programming (Two-pass solution)
    // First pass: top to bottom, left to right
    // Second pass: bottom to top, right to left
    static vector<vector<int>> updateMatrixDP(vector<vector<int>>& mat) {
        if (mat.empty() || mat[0].empty()) return {};
        
        int m = mat.size(), n = mat[0].size();
        vector<vector<int>> dist(m, vector<int>(n, INT_MAX - 10000)); // Avoid overflow
        
        // Initialize cells with 0s
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (mat[i][j] == 0) {
                    dist[i][j] = 0;
                }
            }
        }
        
        // First pass: top to bottom, left to right
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (i > 0) {
                    dist[i][j] = min(dist[i][j], dist[i-1][j] + 1);
                }
                if (j > 0) {
                    dist[i][j] = min(dist[i][j], dist[i][j-1] + 1);
                }
            }
        }
        
        // Second pass: bottom to top, right to left
        for (int i = m - 1; i >= 0; i--) {
            for (int j = n - 1; j >= 0; j--) {
                if (i < m - 1) {
                    dist[i][j] = min(dist[i][j], dist[i+1][j] + 1);
                }
                if (j < n - 1) {
                    dist[i][j] = min(dist[i][j], dist[i][j+1] + 1);
                }
            }
        }
        
        return dist;
    }
    
    // APPROACH 3: BFS with Distance Matrix (More explicit distance tracking)
    static vector<vector<int>> updateMatrixWithDistance(vector<vector<int>>& mat) {
        if (mat.empty() || mat[0].empty()) return {};
        
        int m = mat.size(), n = mat[0].size();
        vector<vector<int>> dist(m, vector<int>(n, -1)); // -1 means unvisited
        queue<pair<int, int>> q;
        
        // Add all 0s to the queue with distance 0
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (mat[i][j] == 0) {
                    dist[i][j] = 0;
                    q.push({i, j});
                }
            }
        }
        
        // Directions
        int dx[] = {-1, 1, 0, 0};
        int dy[] = {0, 0, -1, 1};
        
        // BFS with level tracking
        while (!q.empty()) {
            auto [x, y] = q.front();
            q.pop();
            
            for (int i = 0; i < 4; i++) {
                int nx = x + dx[i];
                int ny = y + dy[i];
                
                if (nx >= 0 && nx < m && ny >= 0 && ny < n && dist[nx][ny] == -1) {
                    dist[nx][ny] = dist[x][y] + 1;
                    q.push({nx, ny});
                }
            }
        }
        
        return dist;
    }
    
    // VARIATION 1: Distance to nearest 1 (Just invert the problem)
    static vector<vector<int>> updateMatrixToNearest1(vector<vector<int>>& mat) {
        if (mat.empty() || mat[0].empty()) return {};
        
        // Invert the matrix (0s become 1s and 1s become 0s)
        int m = mat.size(), n = mat[0].size();
        vector<vector<int>> inverted = mat;
        
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                inverted[i][j] = 1 - inverted[i][j]; // Invert 0 to 1 and 1 to 0
            }
        }
        
        // Use the same algorithm to find distance to nearest 0 (which was 1 in original)
        return updateMatrix(inverted);
    }
    
    // VARIATION 2: Find shortest paths with obstacles
    // 0: empty cell, 1: cell with value, -1: obstacle
    static vector<vector<int>> updateMatrixWithObstacles(vector<vector<int>>& mat) {
        if (mat.empty() || mat[0].empty()) return {};
        
        int m = mat.size(), n = mat[0].size();
        vector<vector<int>> dist(m, vector<int>(n, INT_MAX));
        queue<pair<int, int>> q;
        
        // Add all 0s to the queue
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (mat[i][j] == 0) {
                    dist[i][j] = 0;
                    q.push({i, j});
                } else if (mat[i][j] == -1) { // Obstacle
                    dist[i][j] = -1; // Mark as unreachable
                }
            }
        }
        
        // Directions
        int dx[] = {-1, 1, 0, 0};
        int dy[] = {0, 0, -1, 1};
        
        // BFS
        while (!q.empty()) {
            auto [x, y] = q.front();
            q.pop();
            
            for (int i = 0; i < 4; i++) {
                int nx = x + dx[i];
                int ny = y + dy[i];
                
                if (nx >= 0 && nx < m && ny >= 0 && ny < n && 
                    dist[nx][ny] != -1 && dist[nx][ny] > dist[x][y] + 1) {
                    dist[nx][ny] = dist[x][y] + 1;
                    q.push({nx, ny});
                }
            }
        }
        
        return dist;
    }
    
    // VARIATION 3: Weighted cells (different costs for different cells)
    // Uses Dijkstra's algorithm instead of BFS
    static vector<vector<int>> updateMatrixWeighted(vector<vector<int>>& mat, vector<vector<int>>& weights) {
        if (mat.empty() || mat[0].empty()) return {};
        
        int m = mat.size(), n = mat[0].size();
        vector<vector<int>> dist(m, vector<int>(n, INT_MAX));
        
        // Priority queue for Dijkstra's algorithm: {distance, {row, col}}
        priority_queue<pair<int, pair<int, int>>, vector<pair<int, pair<int, int>>>, greater<>> pq;
        
        // Add all 0s to the priority queue
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (mat[i][j] == 0) {
                    dist[i][j] = 0;
                    pq.push({0, {i, j}});
                }
            }
        }
        
        // Directions
        int dx[] = {-1, 1, 0, 0};
        int dy[] = {0, 0, -1, 1};
        
        // Dijkstra's algorithm
        while (!pq.empty()) {
            auto [d, cell] = pq.top();
            auto [x, y] = cell;
            pq.pop();
            
            // If we've already found a better path, skip
            if (d > dist[x][y]) continue;
            
            for (int i = 0; i < 4; i++) {
                int nx = x + dx[i];
                int ny = y + dy[i];
                
                if (nx >= 0 && nx < m && ny >= 0 && ny < n) {
                    int newDist = dist[x][y] + weights[nx][ny];
                    if (newDist < dist[nx][ny]) {
                        dist[nx][ny] = newDist;
                        pq.push({newDist, {nx, ny}});
                    }
                }
            }
        }
        
        return dist;
    }
};

// Utility class for testing
class TestUtils {
public:
    static void printMatrix(vector<vector<int>>& matrix) {
        for (auto& row : matrix) {
            for (int val : row) {
                if (val == INT_MAX) cout << "∞ ";
                else cout << val << " ";
            }
            cout << "\n";
        }
    }
};

// Test cases
int main() {
    cout << "=== 0/1 MATRIX (DISTANCE MATRIX) ===\n\n";
    
    // Test Case 1: Simple matrix with one 1
    cout << "Test Case 1: Simple Matrix\n";
    vector<vector<int>> mat1 = {
        {0, 0, 0},
        {0, 1, 0},
        {0, 0, 0}
    };
    
    cout << "Input Matrix:\n";
    TestUtils::printMatrix(mat1);
    
    cout << "\nBFS Approach:\n";
    vector<vector<int>> result1 = ZeroOneMatrix::updateMatrix(mat1);
    TestUtils::printMatrix(result1);
    
    cout << "\nDP Approach:\n";
    vector<vector<int>> result1DP = ZeroOneMatrix::updateMatrixDP(mat1);
    TestUtils::printMatrix(result1DP);
    
    // Test Case 2: Matrix with multiple 1s
    cout << "\nTest Case 2: Matrix with Multiple 1s\n";
    vector<vector<int>> mat2 = {
        {0, 0, 0},
        {0, 1, 0},
        {1, 1, 1}
    };
    
    cout << "Input Matrix:\n";
    TestUtils::printMatrix(mat2);
    
    cout << "\nBFS Approach:\n";
    vector<vector<int>> result2 = ZeroOneMatrix::updateMatrix(mat2);
    TestUtils::printMatrix(result2);
    
    // Test Case 3: Matrix with only 0s
    cout << "\nTest Case 3: Matrix with Only 0s\n";
    vector<vector<int>> mat3 = {
        {0, 0, 0},
        {0, 0, 0},
        {0, 0, 0}
    };
    
    cout << "Input Matrix:\n";
    TestUtils::printMatrix(mat3);
    
    cout << "\nBFS Approach:\n";
    vector<vector<int>> result3 = ZeroOneMatrix::updateMatrix(mat3);
    TestUtils::printMatrix(result3);
    
    // Test Case 4: Matrix with only 1s
    cout << "\nTest Case 4: Matrix with Only 1s\n";
    vector<vector<int>> mat4 = {
        {1, 1, 1},
        {1, 1, 1},
        {1, 1, 1}
    };
    
    cout << "Input Matrix:\n";
    TestUtils::printMatrix(mat4);
    
    cout << "\nBFS Approach:\n";
    vector<vector<int>> result4 = ZeroOneMatrix::updateMatrix(mat4);
    TestUtils::printMatrix(result4);
    
    // Test Case 5: Variation - Distance to Nearest 1
    cout << "\nTest Case 5: Variation - Distance to Nearest 1\n";
    vector<vector<int>> mat5 = {
        {1, 1, 1},
        {1, 0, 1},
        {0, 0, 0}
    };
    
    cout << "Input Matrix:\n";
    TestUtils::printMatrix(mat5);
    
    cout << "\nNearest 1 Approach:\n";
    vector<vector<int>> result5 = ZeroOneMatrix::updateMatrixToNearest1(mat5);
    TestUtils::printMatrix(result5);
    
    // Test Case 6: Variation - Matrix with Obstacles
    cout << "\nTest Case 6: Variation - Matrix with Obstacles\n";
    vector<vector<int>> mat6 = {
        {0, 1, 1},
        {1, -1, 1}, // -1 represents obstacle
        {1, 1, 1}
    };
    
    cout << "Input Matrix (where -1 is obstacle):\n";
    TestUtils::printMatrix(mat6);
    
    cout << "\nObstacles Approach:\n";
    vector<vector<int>> result6 = ZeroOneMatrix::updateMatrixWithObstacles(mat6);
    TestUtils::printMatrix(result6);
    
    // Test Case 7: Variation - Weighted Cells
    cout << "\nTest Case 7: Variation - Weighted Cells\n";
    vector<vector<int>> mat7 = {
        {0, 1, 1},
        {1, 1, 1},
        {1, 1, 1}
    };
    
    // Weights for each cell (cost to enter)
    vector<vector<int>> weights7 = {
        {1, 1, 1},
        {1, 3, 1}, // Cell (1,1) has higher cost
        {1, 1, 1}
    };
    
    cout << "Input Matrix:\n";
    TestUtils::printMatrix(mat7);
    
    cout << "\nWeights Matrix:\n";
    TestUtils::printMatrix(weights7);
    
    cout << "\nWeighted Approach:\n";
    vector<vector<int>> result7 = ZeroOneMatrix::updateMatrixWeighted(mat7, weights7);
    TestUtils::printMatrix(result7);
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. Multi-source BFS vs. Single-source BFS:
   - Multi-source BFS: Start from all 0s simultaneously
   - Single-source BFS: Start from each 1 and find nearest 0 (inefficient for this problem)

2. BFS vs. DP Approach:
   - BFS: More intuitive for distance problems, can handle arbitrary distance metrics
   - DP: More efficient in some cases, relies on optimal substructure

3. Time and Space Complexity:
   - Time: O(m*n) for both BFS and DP approaches
   - Space: O(m*n) for BFS queue and distance matrix

4. Edge Cases to Consider:
   - Matrix with only 0s
   - Matrix with only 1s
   - Empty matrix

5. Variations and Extensions:
   - Finding distances to nearest 1 instead of 0
   - Handling obstacles
   - Weighted cells (Dijkstra's algorithm)
   - Different distance metrics (e.g., Manhattan vs. Euclidean)

COMMON MISTAKES TO AVOID:
1. Starting BFS from each 1 instead of from all 0s simultaneously
2. Not checking boundary conditions properly
3. Incorrect initialization of distance matrix
4. Forgetting to mark cells as visited (can cause infinite loops)
5. Using DFS instead of BFS (DFS doesn't guarantee shortest paths)

RELATED PROBLEMS:
1. Walls and Gates
2. Shortest Path in Binary Matrix
3. As Far from Land as Possible
4. Rotting Oranges
5. Shortest Bridge

REAL-WORLD APPLICATIONS:
1. Robot Path Planning: Finding nearest charging stations
2. Image Processing: Feature distance transforms
3. Geographic Information Systems: Proximity analysis
4. Network Design: Finding closest servers
5. Game Development: Distance fields for AI pathfinding
*/
