/*
PROBLEM: Connected Components in Matrix
DIFFICULTY: Hard
COMPANIES: Amazon, Google, Microsoft, Facebook, Uber
LEETCODE: Similar to https://leetcode.com/problems/number-of-islands/

PROBLEM STATEMENT:
Given a binary matrix where 1 represents land and 0 represents water, count the number of connected components.
A group of connected 1s forms a connected component. Two cells are connected if they are adjacent to each other
horizontally, vertically, or diagonally.

Example 1:
Input:
[
  [1, 1, 0, 0, 0],
  [1, 1, 0, 0, 0],
  [0, 0, 1, 0, 0],
  [0, 0, 0, 1, 1]
]
Output: 3
Explanation: The matrix has 3 connected components: [[0,0],[0,1],[1,0],[1,1]], [[2,2]], and [[3,3],[3,4]].

Example 2:
Input:
[
  [1, 0, 1],
  [0, 1, 0],
  [1, 0, 1]
]
Output: 5
Explanation: Each 1 forms its own connected component due to diagonal connections.

APPROACH & INTUITION:
We can use either DFS or BFS to identify connected components. The approach is:
1. Iterate through each cell in the matrix
2. If a cell is land (1) and not visited, start a new DFS/BFS from this cell
3. Mark all connected lands as visited
4. Increment the component count
5. Continue until all cells are processed

Unlike the standard Number of Islands problem, this includes diagonal connections.

TIME COMPLEXITY: O(M×N) where M is the number of rows and N is the number of columns
SPACE COMPLEXITY: O(M×N) for the visited array and recursion/queue stack

SDE II INTERVIEW FOCUS:
- Understanding the difference between 4-directional and 8-directional connectivity
- Efficient traversal of the matrix using DFS/BFS
- Handling edge cases like an empty matrix or a matrix with all 0s or all 1s
- Trade-offs between DFS and BFS approaches
*/

#include <bits/stdc++.h>
using namespace std;

class ConnectedComponentsMatrix {
public:
    // APPROACH 1: DFS to count connected components
    static int countComponentsDFS(vector<vector<int>>& grid) {
        if (grid.empty() || grid[0].empty()) return 0;
        
        int m = grid.size();
        int n = grid[0].size();
        int components = 0;
        
        // Create a visited array
        vector<vector<bool>> visited(m, vector<bool>(n, false));
        
        // Iterate through the grid
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1 && !visited[i][j]) {
                    // Start DFS from this cell
                    dfs(grid, i, j, visited);
                    components++;
                }
            }
        }
        
        return components;
    }
    
private:
    // DFS helper function
    static void dfs(vector<vector<int>>& grid, int i, int j, vector<vector<bool>>& visited) {
        int m = grid.size();
        int n = grid[0].size();
        
        // Check boundaries and if already visited or water
        if (i < 0 || i >= m || j < 0 || j >= n || visited[i][j] || grid[i][j] == 0) {
            return;
        }
        
        // Mark as visited
        visited[i][j] = true;
        
        // Explore all 8 directions (including diagonals)
        // Direction arrays for all 8 directions
        int dx[] = {-1, -1, -1, 0, 0, 1, 1, 1};
        int dy[] = {-1, 0, 1, -1, 1, -1, 0, 1};
        
        for (int k = 0; k < 8; k++) {
            dfs(grid, i + dx[k], j + dy[k], visited);
        }
    }
    
public:
    // APPROACH 2: BFS to count connected components
    static int countComponentsBFS(vector<vector<int>>& grid) {
        if (grid.empty() || grid[0].empty()) return 0;
        
        int m = grid.size();
        int n = grid[0].size();
        int components = 0;
        
        // Create a visited array
        vector<vector<bool>> visited(m, vector<bool>(n, false));
        
        // Direction arrays for all 8 directions
        int dx[] = {-1, -1, -1, 0, 0, 1, 1, 1};
        int dy[] = {-1, 0, 1, -1, 1, -1, 0, 1};
        
        // Iterate through the grid
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1 && !visited[i][j]) {
                    // Start BFS from this cell
                    queue<pair<int, int>> q;
                    q.push({i, j});
                    visited[i][j] = true;
                    
                    while (!q.empty()) {
                        auto [curr_i, curr_j] = q.front();
                        q.pop();
                        
                        // Explore all 8 directions
                        for (int k = 0; k < 8; k++) {
                            int ni = curr_i + dx[k];
                            int nj = curr_j + dy[k];
                            
                            if (ni >= 0 && ni < m && nj >= 0 && nj < n && 
                                grid[ni][nj] == 1 && !visited[ni][nj]) {
                                q.push({ni, nj});
                                visited[ni][nj] = true;
                            }
                        }
                    }
                    
                    components++;
                }
            }
        }
        
        return components;
    }
    
    // APPROACH 3: Union-Find (Disjoint Set) approach
    static int countComponentsUnionFind(vector<vector<int>>& grid) {
        if (grid.empty() || grid[0].empty()) return 0;
        
        int m = grid.size();
        int n = grid[0].size();
        
        // Initialize Union-Find data structure
        DisjointSet ds(m * n);
        
        // Direction arrays for all 8 directions
        int dx[] = {-1, -1, -1, 0, 0, 1, 1, 1};
        int dy[] = {-1, 0, 1, -1, 1, -1, 0, 1};
        
        // Count total land cells
        int landCells = 0;
        
        // First pass: union adjacent land cells
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1) {
                    landCells++;
                    int currIdx = i * n + j;
                    
                    // Check all 8 directions
                    for (int k = 0; k < 8; k++) {
                        int ni = i + dx[k];
                        int nj = j + dy[k];
                        
                        // If valid neighbor is land, union them
                        if (ni >= 0 && ni < m && nj >= 0 && nj < n && grid[ni][nj] == 1) {
                            int neighborIdx = ni * n + nj;
                            ds.unionSets(currIdx, neighborIdx);
                        }
                    }
                }
            }
        }
        
        // Count unique representatives (components)
        unordered_set<int> uniqueReps;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1) {
                    int cellIdx = i * n + j;
                    uniqueReps.insert(ds.find(cellIdx));
                }
            }
        }
        
        return uniqueReps.size();
    }
    
    // VARIATION 1: Find sizes of all connected components
    static vector<int> componentSizes(vector<vector<int>>& grid) {
        if (grid.empty() || grid[0].empty()) return {};
        
        int m = grid.size();
        int n = grid[0].size();
        vector<vector<bool>> visited(m, vector<bool>(n, false));
        vector<int> sizes;
        
        // Direction arrays for all 8 directions
        int dx[] = {-1, -1, -1, 0, 0, 1, 1, 1};
        int dy[] = {-1, 0, 1, -1, 1, -1, 0, 1};
        
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1 && !visited[i][j]) {
                    // Start BFS to count component size
                    int size = 0;
                    queue<pair<int, int>> q;
                    q.push({i, j});
                    visited[i][j] = true;
                    
                    while (!q.empty()) {
                        auto [curr_i, curr_j] = q.front();
                        q.pop();
                        size++;
                        
                        // Explore all 8 directions
                        for (int k = 0; k < 8; k++) {
                            int ni = curr_i + dx[k];
                            int nj = curr_j + dy[k];
                            
                            if (ni >= 0 && ni < m && nj >= 0 && nj < n && 
                                grid[ni][nj] == 1 && !visited[ni][nj]) {
                                q.push({ni, nj});
                                visited[ni][nj] = true;
                            }
                        }
                    }
                    
                    sizes.push_back(size);
                }
            }
        }
        
        // Sort in descending order
        sort(sizes.begin(), sizes.end(), greater<int>());
        
        return sizes;
    }
    
    // VARIATION 2: Find the largest connected component
    static int largestComponent(vector<vector<int>>& grid) {
        if (grid.empty() || grid[0].empty()) return 0;
        
        int m = grid.size();
        int n = grid[0].size();
        vector<vector<bool>> visited(m, vector<bool>(n, false));
        int maxSize = 0;
        
        // Direction arrays for all 8 directions
        int dx[] = {-1, -1, -1, 0, 0, 1, 1, 1};
        int dy[] = {-1, 0, 1, -1, 1, -1, 0, 1};
        
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1 && !visited[i][j]) {
                    // Start BFS to count component size
                    int size = 0;
                    queue<pair<int, int>> q;
                    q.push({i, j});
                    visited[i][j] = true;
                    
                    while (!q.empty()) {
                        auto [curr_i, curr_j] = q.front();
                        q.pop();
                        size++;
                        
                        // Explore all 8 directions
                        for (int k = 0; k < 8; k++) {
                            int ni = curr_i + dx[k];
                            int nj = curr_j + dy[k];
                            
                            if (ni >= 0 && ni < m && nj >= 0 && nj < n && 
                                grid[ni][nj] == 1 && !visited[ni][nj]) {
                                q.push({ni, nj});
                                visited[ni][nj] = true;
                            }
                        }
                    }
                    
                    maxSize = max(maxSize, size);
                }
            }
        }
        
        return maxSize;
    }
    
    // VARIATION 3: Count components with specific shapes (e.g., L-shaped)
    static int countLShapedComponents(vector<vector<int>>& grid) {
        if (grid.empty() || grid[0].empty()) return 0;
        
        int m = grid.size();
        int n = grid[0].size();
        vector<vector<bool>> visited(m, vector<bool>(n, false));
        int lShapedCount = 0;
        
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1 && !visited[i][j]) {
                    // Collect component coordinates
                    vector<pair<int, int>> component;
                    dfsCollectComponent(grid, i, j, visited, component);
                    
                    // Check if component is L-shaped
                    if (isLShaped(component)) {
                        lShapedCount++;
                    }
                }
            }
        }
        
        return lShapedCount;
    }
    
private:
    // DFS to collect component coordinates
    static void dfsCollectComponent(vector<vector<int>>& grid, int i, int j, 
                                 vector<vector<bool>>& visited, 
                                 vector<pair<int, int>>& component) {
        int m = grid.size();
        int n = grid[0].size();
        
        if (i < 0 || i >= m || j < 0 || j >= n || visited[i][j] || grid[i][j] == 0) {
            return;
        }
        
        visited[i][j] = true;
        component.push_back({i, j});
        
        // Direction arrays for all 8 directions
        int dx[] = {-1, -1, -1, 0, 0, 1, 1, 1};
        int dy[] = {-1, 0, 1, -1, 1, -1, 0, 1};
        
        for (int k = 0; k < 8; k++) {
            dfsCollectComponent(grid, i + dx[k], j + dy[k], visited, component);
        }
    }
    
    // Check if a component is L-shaped
    static bool isLShaped(const vector<pair<int, int>>& component) {
        if (component.size() < 3) return false; // Too small for L-shape
        
        // Find bounding box
        int minRow = INT_MAX, maxRow = INT_MIN;
        int minCol = INT_MAX, maxCol = INT_MIN;
        
        for (const auto& [i, j] : component) {
            minRow = min(minRow, i);
            maxRow = max(maxRow, i);
            minCol = min(minCol, j);
            maxCol = max(maxCol, j);
        }
        
        int height = maxRow - minRow + 1;
        int width = maxCol - minCol + 1;
        
        // Create a grid for the component
        vector<vector<bool>> grid(height, vector<bool>(width, false));
        for (const auto& [i, j] : component) {
            grid[i - minRow][j - minCol] = true;
        }
        
        // Count corners (cells with exactly 2 neighbors)
        int corners = 0;
        
        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width; j++) {
                if (grid[i][j]) {
                    int neighbors = 0;
                    
                    // Check 4 directions (not diagonals for corner detection)
                    if (i > 0 && grid[i-1][j]) neighbors++;
                    if (i < height-1 && grid[i+1][j]) neighbors++;
                    if (j > 0 && grid[i][j-1]) neighbors++;
                    if (j < width-1 && grid[i][j+1]) neighbors++;
                    
                    if (neighbors == 1 || neighbors == 2) {
                        corners++;
                    }
                }
            }
        }
        
        // An L-shape has exactly 4 corners
        return corners == 4 && component.size() >= 3;
    }
};

// Disjoint Set implementation for Union-Find approach
class DisjointSet {
private:
    vector<int> parent;
    vector<int> rank;
    
public:
    DisjointSet(int n) {
        parent.resize(n);
        rank.resize(n, 0);
        
        // Initialize each element as its own parent
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }
    
    // Find the representative of the set with path compression
    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]); // Path compression
        }
        return parent[x];
    }
    
    // Union two sets by rank
    void unionSets(int x, int y) {
        int rootX = find(x);
        int rootY = find(y);
        
        if (rootX == rootY) return;
        
        // Union by rank
        if (rank[rootX] < rank[rootY]) {
            parent[rootX] = rootY;
        } else if (rank[rootX] > rank[rootY]) {
            parent[rootY] = rootX;
        } else {
            parent[rootY] = rootX;
            rank[rootX]++;
        }
    }
};

// Test utilities
class TestUtils {
public:
    static void printGrid(const vector<vector<int>>& grid) {
        cout << "Grid:" << endl;
        for (const auto& row : grid) {
            for (int cell : row) {
                cout << cell << " ";
            }
            cout << endl;
        }
        cout << endl;
    }
    
    static void printComponentSizes(const vector<int>& sizes) {
        cout << "Component Sizes: ";
        for (int size : sizes) {
            cout << size << " ";
        }
        cout << endl;
    }
};

// Test cases
int main() {
    cout << "=== CONNECTED COMPONENTS IN MATRIX ===\n\n";
    
    // Test Case 1: Multiple components
    cout << "Test Case 1: Multiple Components\n";
    vector<vector<int>> grid1 = {
        {1, 1, 0, 0, 0},
        {1, 1, 0, 0, 0},
        {0, 0, 1, 0, 0},
        {0, 0, 0, 1, 1}
    };
    
    TestUtils::printGrid(grid1);
    
    cout << "Number of Components (DFS): " << ConnectedComponentsMatrix::countComponentsDFS(grid1) << endl;
    cout << "Number of Components (BFS): " << ConnectedComponentsMatrix::countComponentsBFS(grid1) << endl;
    cout << "Number of Components (Union-Find): " << ConnectedComponentsMatrix::countComponentsUnionFind(grid1) << endl;
    
    // Test Case 2: Diagonal connections
    cout << "\nTest Case 2: Diagonal Connections\n";
    vector<vector<int>> grid2 = {
        {1, 0, 1},
        {0, 1, 0},
        {1, 0, 1}
    };
    
    TestUtils::printGrid(grid2);
    
    cout << "Number of Components (DFS): " << ConnectedComponentsMatrix::countComponentsDFS(grid2) << endl;
    cout << "Number of Components (BFS): " << ConnectedComponentsMatrix::countComponentsBFS(grid2) << endl;
    
    // Test Case 3: Single component with complex shape
    cout << "\nTest Case 3: Single Component with Complex Shape\n";
    vector<vector<int>> grid3 = {
        {1, 1, 1, 0, 0},
        {1, 0, 1, 0, 0},
        {1, 1, 1, 1, 1},
        {0, 0, 1, 0, 1}
    };
    
    TestUtils::printGrid(grid3);
    
    cout << "Number of Components: " << ConnectedComponentsMatrix::countComponentsDFS(grid3) << endl;
    cout << "Largest Component Size: " << ConnectedComponentsMatrix::largestComponent(grid3) << endl;
    
    vector<int> componentSizes = ConnectedComponentsMatrix::componentSizes(grid3);
    TestUtils::printComponentSizes(componentSizes);
    
    // Test Case 4: L-shaped components
    cout << "\nTest Case 4: L-shaped Components\n";
    vector<vector<int>> grid4 = {
        {1, 1, 0, 0, 0},
        {1, 0, 0, 0, 0},
        {0, 0, 1, 1, 0},
        {0, 0, 1, 0, 0}
    };
    
    TestUtils::printGrid(grid4);
    
    cout << "Number of Components: " << ConnectedComponentsMatrix::countComponentsDFS(grid4) << endl;
    cout << "Number of L-shaped Components: " << ConnectedComponentsMatrix::countLShapedComponents(grid4) << endl;
    
    // Test Case 5: Empty grid
    cout << "\nTest Case 5: Empty Grid\n";
    vector<vector<int>> grid5 = {};
    
    cout << "Number of Components: " << ConnectedComponentsMatrix::countComponentsDFS(grid5) << endl;
    
    // Test Case 6: Grid with all 1s
    cout << "\nTest Case 6: Grid with All 1s\n";
    vector<vector<int>> grid6 = {
        {1, 1, 1},
        {1, 1, 1},
        {1, 1, 1}
    };
    
    TestUtils::printGrid(grid6);
    
    cout << "Number of Components: " << ConnectedComponentsMatrix::countComponentsDFS(grid6) << endl;
    cout << "Largest Component Size: " << ConnectedComponentsMatrix::largestComponent(grid6) << endl;
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. Connected Components in Graph Theory:
   - Definition: A connected component is a subgraph where any two vertices are connected by a path
   - In a matrix, connected components are formed by adjacent cells with the same value

2. 4-Directional vs. 8-Directional Connectivity:
   - 4-directional: Only horizontal and vertical connections (N, E, S, W)
   - 8-directional: Includes diagonal connections (N, NE, E, SE, S, SW, W, NW)
   - The choice affects the number and shape of components identified

3. DFS vs. BFS for Component Identification:
   - DFS: More intuitive with recursive implementation, may lead to stack overflow for large matrices
   - BFS: Better for finding the shortest path, more memory-efficient for large matrices
   - Both have the same time complexity: O(M×N)

4. Union-Find (Disjoint Set) Approach:
   - Efficiently tracks connected components
   - Useful for dynamic connectivity problems
   - Time complexity depends on the implementation (with path compression and union by rank: almost O(M×N))

5. Applications:
   - Image segmentation
   - Connected region labeling
   - Cluster analysis
   - Game board analysis (e.g., Go, Minesweeper)

COMMON MISTAKES TO AVOID:
1. Not handling diagonal connections if required by the problem
2. Incorrectly implementing the visited array logic
3. Not handling edge cases (empty matrix, single-cell matrix)
4. Confusing 4-directional and 8-directional connectivity
5. Stack overflow due to deep recursion in DFS for large matrices

RELATED PROBLEMS:
1. Number of Islands
2. Max Area of Island
3. Surrounded Regions
4. Pacific Atlantic Water Flow
5. Word Search

REAL-WORLD APPLICATIONS:
1. Image Processing: Identifying objects or regions in images
2. Network Analysis: Finding connected subnetworks
3. Social Network Analysis: Identifying communities
4. Geographic Information Systems: Analyzing land formations or territories
5. Game AI: Analyzing board positions and connected pieces
*/
