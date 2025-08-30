/*
PROBLEM: Number of Enclaves
DIFFICULTY: Hard
COMPANIES: Google, Amazon, Microsoft, Facebook, Bloomberg
LEETCODE: https://leetcode.com/problems/number-of-enclaves/

PROBLEM STATEMENT:
You are given an m x n binary matrix grid, where 0 represents a sea cell and 1 represents a land cell.

A move consists of walking from one land cell to another adjacent (4-directionally) land cell or walking off the boundary of the grid.

Return the number of land cells in grid for which we cannot walk off the boundary of the grid in any number of moves.

Example 1:
Input: grid = [[0,0,0,0],[1,0,1,0],[0,1,1,0],[0,0,0,0]]
Output: 3
Explanation: There are three 1s that are enclosed by 0s, and one 1 that is not enclosed because its on the boundary.

Example 2:
Input: grid = [[0,1,1,0],[0,0,1,0],[0,0,1,0],[0,0,0,0]]
Output: 0
Explanation: All 1s are either on the boundary or can reach the boundary.

APPROACH & INTUITION:
This problem is similar to "Surrounded Regions" but asks for the count of land cells that cannot reach the boundary.
1. Find all land cells (1's) on the boundary
2. Use DFS/BFS to mark all land cells connected to the boundary
3. Count the remaining unmarked land cells

TIME COMPLEXITY: O(m × n) where m and n are the dimensions of the grid
SPACE COMPLEXITY: O(m × n) for the recursive call stack in worst case

SDE II INTERVIEW FOCUS:
- DFS/BFS implementation for flood fill
- Handling grid boundaries properly
- Time and space complexity analysis
- Problem variations

VARIATIONS:
1. Find the largest enclave (maximum number of connected land cells that can't reach boundary)
2. Find the minimum number of cells to flip to allow all land cells to reach boundary
3. Count enclaves with different shapes or constraints
*/

#include <bits/stdc++.h>
using namespace std;

class NumberOfEnclaves {
public:
    // APPROACH 1: DFS - Mark boundary-connected land cells
    static int numEnclaves(vector<vector<int>>& grid) {
        if (grid.empty() || grid[0].empty()) return 0;
        
        int m = grid.size();
        int n = grid[0].size();
        
        // Step 1: Mark all boundary-connected land cells
        
        // Check first and last row
        for (int j = 0; j < n; j++) {
            if (grid[0][j] == 1) {
                dfs(grid, 0, j);
            }
            if (grid[m-1][j] == 1) {
                dfs(grid, m-1, j);
            }
        }
        
        // Check first and last column
        for (int i = 0; i < m; i++) {
            if (grid[i][0] == 1) {
                dfs(grid, i, 0);
            }
            if (grid[i][n-1] == 1) {
                dfs(grid, i, n-1);
            }
        }
        
        // Step 2: Count unmarked land cells (enclaves)
        int enclaves = 0;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1) {
                    enclaves++;
                } else if (grid[i][j] == 2) { // Restore marked cells
                    grid[i][j] = 1;
                }
            }
        }
        
        return enclaves;
    }
    
private:
    // DFS to mark connected land cells as '2'
    static void dfs(vector<vector<int>>& grid, int i, int j) {
        int m = grid.size();
        int n = grid[0].size();
        
        // Check boundaries and if cell is land
        if (i < 0 || i >= m || j < 0 || j >= n || grid[i][j] != 1) {
            return;
        }
        
        // Mark as visited
        grid[i][j] = 2;
        
        // Visit all 4 directions
        dfs(grid, i+1, j);
        dfs(grid, i-1, j);
        dfs(grid, i, j+1);
        dfs(grid, i, j-1);
    }
    
public:
    // APPROACH 2: BFS - Mark boundary-connected land cells
    static int numEnclavesBFS(vector<vector<int>>& grid) {
        if (grid.empty() || grid[0].empty()) return 0;
        
        int m = grid.size();
        int n = grid[0].size();
        queue<pair<int, int>> q;
        
        // Add all boundary land cells to queue
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if ((i == 0 || i == m-1 || j == 0 || j == n-1) && grid[i][j] == 1) {
                    q.push({i, j});
                    grid[i][j] = 2; // Mark as visited
                }
            }
        }
        
        // Direction arrays
        int dx[] = {-1, 1, 0, 0};
        int dy[] = {0, 0, -1, 1};
        
        // BFS to mark all connected land cells
        while (!q.empty()) {
            auto [x, y] = q.front();
            q.pop();
            
            for (int k = 0; k < 4; k++) {
                int nx = x + dx[k];
                int ny = y + dy[k];
                
                if (nx >= 0 && nx < m && ny >= 0 && ny < n && grid[nx][ny] == 1) {
                    grid[nx][ny] = 2;
                    q.push({nx, ny});
                }
            }
        }
        
        // Count unmarked land cells (enclaves)
        int enclaves = 0;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1) {
                    enclaves++;
                } else if (grid[i][j] == 2) { // Restore marked cells
                    grid[i][j] = 1;
                }
            }
        }
        
        return enclaves;
    }
    
    // VARIATION 1: Find the largest enclave
    static int largestEnclave(vector<vector<int>>& grid) {
        if (grid.empty() || grid[0].empty()) return 0;
        
        int m = grid.size();
        int n = grid[0].size();
        vector<vector<int>> gridCopy = grid; // Make a copy to preserve the original grid
        
        // Mark all boundary-connected land cells
        for (int j = 0; j < n; j++) {
            if (gridCopy[0][j] == 1) dfs(gridCopy, 0, j);
            if (gridCopy[m-1][j] == 1) dfs(gridCopy, m-1, j);
        }
        
        for (int i = 0; i < m; i++) {
            if (gridCopy[i][0] == 1) dfs(gridCopy, i, 0);
            if (gridCopy[i][n-1] == 1) dfs(gridCopy, i, n-1);
        }
        
        // Find the largest enclave
        int maxSize = 0;
        
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (gridCopy[i][j] == 1) {
                    int size = measureEnclaveSize(gridCopy, i, j);
                    maxSize = max(maxSize, size);
                }
            }
        }
        
        // Restore the grid
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (gridCopy[i][j] == 2 || gridCopy[i][j] == 3) {
                    gridCopy[i][j] = 1;
                }
            }
        }
        
        return maxSize;
    }
    
private:
    // Measure size of an enclave and mark it as '3'
    static int measureEnclaveSize(vector<vector<int>>& grid, int i, int j) {
        int m = grid.size();
        int n = grid[0].size();
        
        if (i < 0 || i >= m || j < 0 || j >= n || grid[i][j] != 1) {
            return 0;
        }
        
        grid[i][j] = 3; // Mark as visited with a different value
        
        int size = 1 + 
            measureEnclaveSize(grid, i+1, j) +
            measureEnclaveSize(grid, i-1, j) +
            measureEnclaveSize(grid, i, j+1) +
            measureEnclaveSize(grid, i, j-1);
            
        return size;
    }
    
public:
    // VARIATION 2: Minimum cells to flip to allow all land cells to reach boundary
    static int minFlips(vector<vector<int>>& grid) {
        if (grid.empty() || grid[0].empty()) return 0;
        
        int m = grid.size();
        int n = grid[0].size();
        vector<vector<int>> gridCopy = grid;
        
        // Mark all boundary-connected land cells
        for (int j = 0; j < n; j++) {
            if (gridCopy[0][j] == 1) dfs(gridCopy, 0, j);
            if (gridCopy[m-1][j] == 1) dfs(gridCopy, m-1, j);
        }
        
        for (int i = 0; i < m; i++) {
            if (gridCopy[i][0] == 1) dfs(gridCopy, i, 0);
            if (gridCopy[i][n-1] == 1) dfs(gridCopy, i, n-1);
        }
        
        // Find all enclaves and their boundary cells
        vector<vector<int>> enclaves;
        vector<pair<int, int>> boundaries;
        
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (gridCopy[i][j] == 1) {
                    // Find an enclave
                    vector<pair<int, int>> enclave;
                    vector<pair<int, int>> enclaveBoundary;
                    findEnclaveAndBoundary(gridCopy, i, j, enclave, enclaveBoundary);
                    
                    // Add to list
                    if (!enclave.empty()) {
                        for (auto& cell : enclave) {
                            enclaves.push_back({cell.first, cell.second});
                        }
                        
                        // Find the shortest boundary to the outside
                        if (!enclaveBoundary.empty()) {
                            auto shortestBoundary = *min_element(enclaveBoundary.begin(), enclaveBoundary.end(),
                                [&](const auto& a, const auto& b) {
                                    return (a.first == 0 || a.first == m-1 || a.second == 0 || a.second == n-1) ||
                                           ((b.first != 0 && b.first != m-1 && b.second != 0 && b.second != n-1) &&
                                            (abs(a.first) + abs(a.second) < abs(b.first) + abs(b.second)));
                                });
                            boundaries.push_back(shortestBoundary);
                        }
                    }
                }
            }
        }
        
        // The minimum number of cells to flip is the number of unique boundaries
        set<pair<int, int>> uniqueBoundaries(boundaries.begin(), boundaries.end());
        return uniqueBoundaries.size();
    }
    
private:
    // Find an enclave and its boundary cells
    static void findEnclaveAndBoundary(vector<vector<int>>& grid, int i, int j, 
                                      vector<pair<int, int>>& enclave,
                                      vector<pair<int, int>>& boundary) {
        int m = grid.size();
        int n = grid[0].size();
        
        if (i < 0 || i >= m || j < 0 || j >= n) {
            return;
        }
        
        if (grid[i][j] == 0) {
            boundary.push_back({i, j});
            return;
        }
        
        if (grid[i][j] != 1) {
            return;
        }
        
        grid[i][j] = 3; // Mark as visited
        enclave.push_back({i, j});
        
        // Check all 4 directions
        findEnclaveAndBoundary(grid, i+1, j, enclave, boundary);
        findEnclaveAndBoundary(grid, i-1, j, enclave, boundary);
        findEnclaveAndBoundary(grid, i, j+1, enclave, boundary);
        findEnclaveAndBoundary(grid, i, j-1, enclave, boundary);
    }
    
public:
    // VARIATION 3: Count enclaves of specific shapes (e.g., L-shaped)
    static int countShapedEnclaves(vector<vector<int>>& grid) {
        if (grid.empty() || grid[0].empty()) return 0;
        
        int m = grid.size();
        int n = grid[0].size();
        vector<vector<int>> gridCopy = grid;
        
        // Mark all boundary-connected land cells
        for (int j = 0; j < n; j++) {
            if (gridCopy[0][j] == 1) dfs(gridCopy, 0, j);
            if (gridCopy[m-1][j] == 1) dfs(gridCopy, m-1, j);
        }
        
        for (int i = 0; i < m; i++) {
            if (gridCopy[i][0] == 1) dfs(gridCopy, i, 0);
            if (gridCopy[i][n-1] == 1) dfs(gridCopy, i, n-1);
        }
        
        // Count L-shaped enclaves
        int lShapedCount = 0;
        
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (gridCopy[i][j] == 1) {
                    vector<pair<int, int>> enclaveCells;
                    collectEnclaveCells(gridCopy, i, j, enclaveCells);
                    
                    if (isLShaped(enclaveCells)) {
                        lShapedCount++;
                    }
                }
            }
        }
        
        return lShapedCount;
    }
    
private:
    // Collect all cells in an enclave
    static void collectEnclaveCells(vector<vector<int>>& grid, int i, int j, 
                                   vector<pair<int, int>>& cells) {
        int m = grid.size();
        int n = grid[0].size();
        
        if (i < 0 || i >= m || j < 0 || j >= n || grid[i][j] != 1) {
            return;
        }
        
        grid[i][j] = 3; // Mark as visited
        cells.push_back({i, j});
        
        // Check all 4 directions
        collectEnclaveCells(grid, i+1, j, cells);
        collectEnclaveCells(grid, i-1, j, cells);
        collectEnclaveCells(grid, i, j+1, cells);
        collectEnclaveCells(grid, i, j-1, cells);
    }
    
    // Check if cells form an L-shape
    static bool isLShaped(const vector<pair<int, int>>& cells) {
        // An L-shape needs at least 3 cells
        if (cells.size() < 3) return false;
        
        // Find the bounding box
        int minX = INT_MAX, maxX = INT_MIN;
        int minY = INT_MAX, maxY = INT_MIN;
        
        for (const auto& [x, y] : cells) {
            minX = min(minX, x);
            maxX = max(maxX, x);
            minY = min(minY, y);
            maxY = max(maxY, y);
        }
        
        int width = maxX - minX + 1;
        int height = maxY - minY + 1;
        
        // Check if cells fit in an L-shape pattern
        // A simple heuristic: width + height - 1 should equal the number of cells
        // and width >= 2 and height >= 2
        if (width >= 2 && height >= 2 && cells.size() == width + height - 1) {
            // Create a grid representing the cells
            vector<vector<bool>> shape(width, vector<bool>(height, false));
            
            for (const auto& [x, y] : cells) {
                shape[x - minX][y - minY] = true;
            }
            
            // Check for L-shape: should have a corner and two arms
            int corners = 0;
            
            for (int x = 0; x < width; x++) {
                for (int y = 0; y < height; y++) {
                    if (shape[x][y]) {
                        int neighbors = 0;
                        
                        // Check 4 directions
                        if (x > 0 && shape[x-1][y]) neighbors++;
                        if (x < width-1 && shape[x+1][y]) neighbors++;
                        if (y > 0 && shape[x][y-1]) neighbors++;
                        if (y < height-1 && shape[x][y+1]) neighbors++;
                        
                        // A corner has exactly 2 neighbors
                        if (neighbors == 2) {
                            corners++;
                        }
                    }
                }
            }
            
            // An L-shape has exactly 3 corners
            return corners == 3;
        }
        
        return false;
    }
};

// Utility function for testing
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
};

// Test cases
int main() {
    cout << "=== NUMBER OF ENCLAVES ===\n\n";
    
    // Test Case 1: Standard example
    cout << "Test Case 1: Standard Example\n";
    vector<vector<int>> grid1 = {
        {0, 0, 0, 0},
        {1, 0, 1, 0},
        {0, 1, 1, 0},
        {0, 0, 0, 0}
    };
    
    cout << "Original Grid:\n";
    TestUtils::printGrid(grid1);
    
    // Make a copy for each approach
    vector<vector<int>> grid1Copy1 = grid1;
    vector<vector<int>> grid1Copy2 = grid1;
    
    cout << "\nNumber of Enclaves (DFS): " << NumberOfEnclaves::numEnclaves(grid1Copy1) << "\n";
    cout << "Number of Enclaves (BFS): " << NumberOfEnclaves::numEnclavesBFS(grid1Copy2) << "\n";
    
    // Test Case 2: No enclaves (all can reach boundary)
    cout << "\nTest Case 2: No Enclaves\n";
    vector<vector<int>> grid2 = {
        {0, 1, 1, 0},
        {0, 0, 1, 0},
        {0, 0, 1, 0},
        {0, 0, 0, 0}
    };
    
    cout << "Original Grid:\n";
    TestUtils::printGrid(grid2);
    
    cout << "\nNumber of Enclaves: " << NumberOfEnclaves::numEnclaves(grid2) << "\n";
    
    // Test Case 3: All land cells are enclaves
    cout << "\nTest Case 3: All Enclaves\n";
    vector<vector<int>> grid3 = {
        {0, 0, 0, 0},
        {0, 1, 1, 0},
        {0, 1, 1, 0},
        {0, 0, 0, 0}
    };
    
    cout << "Original Grid:\n";
    TestUtils::printGrid(grid3);
    
    cout << "\nNumber of Enclaves: " << NumberOfEnclaves::numEnclaves(grid3) << "\n";
    
    // Test Case 4: Largest enclave
    cout << "\nTest Case 4: Largest Enclave\n";
    vector<vector<int>> grid4 = {
        {0, 0, 0, 0, 0},
        {0, 1, 1, 1, 0},
        {0, 1, 0, 1, 0},
        {0, 1, 1, 1, 0},
        {0, 0, 0, 0, 0}
    };
    
    cout << "Original Grid:\n";
    TestUtils::printGrid(grid4);
    
    cout << "\nLargest Enclave Size: " << NumberOfEnclaves::largestEnclave(grid4) << "\n";
    
    // Test Case 5: Min flips to connect all land
    cout << "\nTest Case 5: Minimum Flips\n";
    vector<vector<int>> grid5 = {
        {0, 0, 0, 0},
        {0, 1, 1, 0},
        {0, 0, 1, 0},
        {0, 0, 0, 0}
    };
    
    cout << "Original Grid:\n";
    TestUtils::printGrid(grid5);
    
    cout << "\nMinimum Flips: " << NumberOfEnclaves::minFlips(grid5) << "\n";
    
    // Test Case 6: Edge cases
    cout << "\nTest Case 6: Edge Cases\n";
    
    // Empty grid
    vector<vector<int>> grid6a;
    cout << "Empty Grid: " << NumberOfEnclaves::numEnclaves(grid6a) << "\n";
    
    // Single cell
    vector<vector<int>> grid6b = {{1}};
    cout << "Single Cell: " << NumberOfEnclaves::numEnclaves(grid6b) << "\n";
    
    // All land
    vector<vector<int>> grid6c = {
        {1, 1, 1},
        {1, 1, 1},
        {1, 1, 1}
    };
    cout << "All Land: " << NumberOfEnclaves::numEnclaves(grid6c) << "\n";
    
    // All water
    vector<vector<int>> grid6d = {
        {0, 0, 0},
        {0, 0, 0},
        {0, 0, 0}
    };
    cout << "All Water: " << NumberOfEnclaves::numEnclaves(grid6d) << "\n";
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. Similar Problems:
   - This problem is similar to "Surrounded Regions" and "Number of Islands"
   - The key difference is that we're interested in cells that can't reach the boundary

2. DFS vs BFS Approach:
   - Both approaches work with similar time complexity
   - DFS is often more concise for this type of problem
   - BFS might be more efficient for very large grids due to stack overflow risk with DFS

3. In-place Modification:
   - Marking visited cells with a different value (e.g., 2 or 3) saves space
   - Remember to restore the original grid if needed for multiple operations

4. Time and Space Complexity:
   - Time: O(m*n) for all approaches, as we visit each cell at most twice
   - Space: O(m*n) for the recursive call stack in worst case

5. Edge Cases to Consider:
   - Empty grid
   - Grid with all land cells
   - Grid with all water cells
   - Grid with a single cell

COMMON MISTAKES TO AVOID:
1. Forgetting to check all boundary cells
2. Not handling edge cases properly
3. Incorrectly counting cells (e.g., counting marked cells instead of unmarked)
4. Forgetting to restore the grid after marking
5. Stack overflow for large grids with deep recursion

RELATED PROBLEMS:
1. Surrounded Regions
2. Number of Islands
3. Max Area of Island
4. Pacific Atlantic Water Flow
5. Island Perimeter

REAL-WORLD APPLICATIONS:
1. Geographic Information Systems: Finding landlocked regions
2. Network Security: Identifying isolated network segments
3. Game Development: Calculating unreachable areas in maps
4. Urban Planning: Identifying areas with limited access
5. Circuit Design: Finding isolated components in a circuit board
*/
