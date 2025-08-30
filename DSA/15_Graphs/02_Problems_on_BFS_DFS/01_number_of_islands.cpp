/*
PROBLEM: Number of Islands
DIFFICULTY: Medium
COMPANIES: Google, Amazon, Microsoft, Facebook, Apple, Netflix, Uber, LinkedIn
LEETCODE: https://leetcode.com/problems/number-of-islands/

PROBLEM STATEMENT:
Given an m x n 2D binary grid which represents a map of '1's (land) and '0's (water),
return the number of islands.

An island is surrounded by water and is formed by connecting adjacent lands horizontally 
or vertically. You may assume all four edges of the grid are all surrounded by water.

Example 1:
Input: grid = [
  ["1","1","1","1","0"],
  ["1","1","0","1","0"],
  ["1","1","0","0","0"],
  ["0","0","0","0","0"]
]
Output: 2

Example 2:
Input: grid = [
  ["1","1","0","0","0"],
  ["1","1","0","0","0"],
  ["0","0","1","0","0"],
  ["0","0","0","1","1"]
]
Output: 3

APPROACH & INTUITION:
This is a classic connected components problem on a 2D grid.
Each island is a connected component of '1's.

We can solve this using either DFS or BFS:
1. Iterate through each cell in the grid
2. When we find a '1' that hasn't been visited, it's a new island
3. Use DFS/BFS to mark all connected '1's as visited
4. Count the number of times we start a new DFS/BFS

TIME COMPLEXITY: O(M × N) where M = rows, N = columns
SPACE COMPLEXITY: O(M × N) in worst case for recursion stack or queue

SDE II INTERVIEW FOCUS:
- Explain both DFS and BFS approaches
- Discuss space optimization techniques
- Handle edge cases (empty grid, all water, all land)
- Variations: count island sizes, largest island, etc.
- In-place modification vs separate visited array

VARIATIONS:
1. Count number of islands (this problem)
2. Find the largest island
3. Number of distinct islands
4. Number of closed islands
5. Max area of island
*/

#include <bits/stdc++.h>
using namespace std;

class NumberOfIslands {
public:
    // APPROACH 1: DFS (Recursive)
    // Most intuitive and commonly used approach
    static int numIslandsDFS(vector<vector<char>>& grid) {
        if (grid.empty() || grid[0].empty()) return 0;
        
        int m = grid.size(), n = grid[0].size();
        int islands = 0;
        
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == '1') {
                    islands++;
                    dfsMarkIsland(grid, i, j, m, n);
                }
            }
        }
        
        return islands;
    }
    
private:
    static void dfsMarkIsland(vector<vector<char>>& grid, int i, int j, int m, int n) {
        // Base case: out of bounds or water/visited
        if (i < 0 || i >= m || j < 0 || j >= n || grid[i][j] != '1') {
            return;
        }
        
        // Mark current cell as visited
        grid[i][j] = '0'; // or use '2' to distinguish from original water
        
        // Explore all 4 directions
        dfsMarkIsland(grid, i - 1, j, m, n); // Up
        dfsMarkIsland(grid, i + 1, j, m, n); // Down
        dfsMarkIsland(grid, i, j - 1, m, n); // Left
        dfsMarkIsland(grid, i, j + 1, m, n); // Right
    }
    
public:
    // APPROACH 2: DFS (Iterative using Stack)
    // Avoids recursion stack overflow for large grids
    static int numIslandsDFSIterative(vector<vector<char>>& grid) {
        if (grid.empty() || grid[0].empty()) return 0;
        
        int m = grid.size(), n = grid[0].size();
        int islands = 0;
        
        // Directions: up, down, left, right
        int dx[] = {-1, 1, 0, 0};
        int dy[] = {0, 0, -1, 1};
        
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == '1') {
                    islands++;
                    
                    // Use stack for iterative DFS
                    stack<pair<int, int>> st;
                    st.push({i, j});
                    grid[i][j] = '0'; // Mark as visited
                    
                    while (!st.empty()) {
                        auto [x, y] = st.top();
                        st.pop();
                        
                        // Explore all 4 directions
                        for (int k = 0; k < 4; k++) {
                            int nx = x + dx[k];
                            int ny = y + dy[k];
                            
                            if (nx >= 0 && nx < m && ny >= 0 && ny < n && grid[nx][ny] == '1') {
                                grid[nx][ny] = '0'; // Mark as visited
                                st.push({nx, ny});
                            }
                        }
                    }
                }
            }
        }
        
        return islands;
    }
    
    // APPROACH 3: BFS using Queue
    // Level-by-level exploration, good for finding shortest paths
    static int numIslandsBFS(vector<vector<char>>& grid) {
        if (grid.empty() || grid[0].empty()) return 0;
        
        int m = grid.size(), n = grid[0].size();
        int islands = 0;
        
        // Directions: up, down, left, right
        int dx[] = {-1, 1, 0, 0};
        int dy[] = {0, 0, -1, 1};
        
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == '1') {
                    islands++;
                    
                    // Use queue for BFS
                    queue<pair<int, int>> q;
                    q.push({i, j});
                    grid[i][j] = '0'; // Mark as visited
                    
                    while (!q.empty()) {
                        auto [x, y] = q.front();
                        q.pop();
                        
                        // Explore all 4 directions
                        for (int k = 0; k < 4; k++) {
                            int nx = x + dx[k];
                            int ny = y + dy[k];
                            
                            if (nx >= 0 && nx < m && ny >= 0 && ny < n && grid[nx][ny] == '1') {
                                grid[nx][ny] = '0'; // Mark as visited
                                q.push({nx, ny});
                            }
                        }
                    }
                }
            }
        }
        
        return islands;
    }
    
    // APPROACH 4: Union-Find (Disjoint Set Union)
    // Advanced approach, useful for dynamic connectivity problems
    class UnionFind {
    private:
        vector<int> parent, rank;
        int components;
        
    public:
        UnionFind(int n) : parent(n), rank(n, 0), components(0) {
            for (int i = 0; i < n; i++) {
                parent[i] = i;
            }
        }
        
        int find(int x) {
            if (parent[x] != x) {
                parent[x] = find(parent[x]); // Path compression
            }
            return parent[x];
        }
        
        void unite(int x, int y) {
            int px = find(x), py = find(y);
            if (px == py) return;
            
            // Union by rank
            if (rank[px] < rank[py]) {
                parent[px] = py;
            } else if (rank[px] > rank[py]) {
                parent[py] = px;
            } else {
                parent[py] = px;
                rank[px]++;
            }
            components--;
        }
        
        void addComponent() {
            components++;
        }
        
        int getComponents() {
            return components;
        }
    };
    
    static int numIslandsUnionFind(vector<vector<char>>& grid) {
        if (grid.empty() || grid[0].empty()) return 0;
        
        int m = grid.size(), n = grid[0].size();
        UnionFind uf(m * n);
        
        // Directions: right, down (we only need to check these to avoid duplicates)
        int dx[] = {0, 1};
        int dy[] = {1, 0};
        
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == '1') {
                    uf.addComponent();
                    
                    // Check right and down neighbors
                    for (int k = 0; k < 2; k++) {
                        int ni = i + dx[k];
                        int nj = j + dy[k];
                        
                        if (ni < m && nj < n && grid[ni][nj] == '1') {
                            uf.unite(i * n + j, ni * n + nj);
                        }
                    }
                }
            }
        }
        
        return uf.getComponents();
    }
    
    // VARIATION 1: Count islands without modifying the original grid
    static int numIslandsPreserveGrid(vector<vector<char>>& grid) {
        if (grid.empty() || grid[0].empty()) return 0;
        
        int m = grid.size(), n = grid[0].size();
        vector<vector<bool>> visited(m, vector<bool>(n, false));
        int islands = 0;
        
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == '1' && !visited[i][j]) {
                    islands++;
                    dfsWithVisited(grid, visited, i, j, m, n);
                }
            }
        }
        
        return islands;
    }
    
private:
    static void dfsWithVisited(vector<vector<char>>& grid, vector<vector<bool>>& visited,
                              int i, int j, int m, int n) {
        if (i < 0 || i >= m || j < 0 || j >= n || grid[i][j] != '1' || visited[i][j]) {
            return;
        }
        
        visited[i][j] = true;
        
        // Explore all 4 directions
        dfsWithVisited(grid, visited, i - 1, j, m, n);
        dfsWithVisited(grid, visited, i + 1, j, m, n);
        dfsWithVisited(grid, visited, i, j - 1, m, n);
        dfsWithVisited(grid, visited, i, j + 1, m, n);
    }
    
public:
    // VARIATION 2: Find the size of each island
    static vector<int> getIslandSizes(vector<vector<char>>& grid) {
        if (grid.empty() || grid[0].empty()) return {};
        
        int m = grid.size(), n = grid[0].size();
        vector<int> islandSizes;
        
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == '1') {
                    int size = dfsCountSize(grid, i, j, m, n);
                    islandSizes.push_back(size);
                }
            }
        }
        
        return islandSizes;
    }
    
private:
    static int dfsCountSize(vector<vector<char>>& grid, int i, int j, int m, int n) {
        if (i < 0 || i >= m || j < 0 || j >= n || grid[i][j] != '1') {
            return 0;
        }
        
        grid[i][j] = '0'; // Mark as visited
        
        // Count current cell + all connected cells
        return 1 + dfsCountSize(grid, i - 1, j, m, n) +
                   dfsCountSize(grid, i + 1, j, m, n) +
                   dfsCountSize(grid, i, j - 1, m, n) +
                   dfsCountSize(grid, i, j + 1, m, n);
    }
    
public:
    // VARIATION 3: Find the largest island
    static int maxAreaOfIsland(vector<vector<char>>& grid) {
        if (grid.empty() || grid[0].empty()) return 0;
        
        int m = grid.size(), n = grid[0].size();
        int maxArea = 0;
        
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == '1') {
                    int area = dfsCountSize(grid, i, j, m, n);
                    maxArea = max(maxArea, area);
                }
            }
        }
        
        return maxArea;
    }
};

// Utility functions for testing
class TestUtils {
public:
    static vector<vector<char>> createGrid(vector<string>& rows) {
        vector<vector<char>> grid;
        for (string& row : rows) {
            vector<char> gridRow(row.begin(), row.end());
            grid.push_back(gridRow);
        }
        return grid;
    }
    
    static void printGrid(vector<vector<char>>& grid) {
        for (auto& row : grid) {
            for (char c : row) {
                cout << c << " ";
            }
            cout << "\n";
        }
    }
    
    static vector<vector<char>> copyGrid(vector<vector<char>>& original) {
        return vector<vector<char>>(original);
    }
};

// Comprehensive test cases
int main() {
    cout << "=== NUMBER OF ISLANDS - COMPREHENSIVE TESTING ===\n\n";
    
    // Test Case 1: Basic example
    cout << "Test Case 1: Basic Grid\n";
    vector<string> test1 = {
        "11110",
        "11010",
        "11000",
        "00000"
    };
    vector<vector<char>> grid1 = TestUtils::createGrid(test1);
    
    cout << "Original Grid:\n";
    TestUtils::printGrid(grid1);
    
    vector<vector<char>> grid1_copy1 = TestUtils::copyGrid(grid1);
    vector<vector<char>> grid1_copy2 = TestUtils::copyGrid(grid1);
    vector<vector<char>> grid1_copy3 = TestUtils::copyGrid(grid1);
    vector<vector<char>> grid1_copy4 = TestUtils::copyGrid(grid1);
    
    cout << "DFS Recursive: " << NumberOfIslands::numIslandsDFS(grid1_copy1) << "\n";
    cout << "DFS Iterative: " << NumberOfIslands::numIslandsDFSIterative(grid1_copy2) << "\n";
    cout << "BFS: " << NumberOfIslands::numIslandsBFS(grid1_copy3) << "\n";
    cout << "Union-Find: " << NumberOfIslands::numIslandsUnionFind(grid1_copy4) << "\n";
    cout << "Preserve Grid: " << NumberOfIslands::numIslandsPreserveGrid(grid1) << "\n\n";
    
    // Test Case 2: Multiple islands
    cout << "Test Case 2: Multiple Islands\n";
    vector<string> test2 = {
        "11000",
        "11000",
        "00100",
        "00011"
    };
    vector<vector<char>> grid2 = TestUtils::createGrid(test2);
    
    cout << "Original Grid:\n";
    TestUtils::printGrid(grid2);
    
    vector<vector<char>> grid2_copy = TestUtils::copyGrid(grid2);
    cout << "Number of Islands: " << NumberOfIslands::numIslandsDFS(grid2_copy) << "\n";
    
    // Test island sizes
    vector<vector<char>> grid2_copy2 = TestUtils::copyGrid(grid2);
    vector<int> sizes = NumberOfIslands::getIslandSizes(grid2_copy2);
    cout << "Island Sizes: ";
    for (int size : sizes) {
        cout << size << " ";
    }
    cout << "\n";
    
    // Test max area
    vector<vector<char>> grid2_copy3 = TestUtils::copyGrid(grid2);
    cout << "Max Island Area: " << NumberOfIslands::maxAreaOfIsland(grid2_copy3) << "\n\n";
    
    // Test Case 3: Edge cases
    cout << "Test Case 3: Edge Cases\n";
    
    // All water
    vector<string> test3a = {"000", "000", "000"};
    vector<vector<char>> grid3a = TestUtils::createGrid(test3a);
    cout << "All water: " << NumberOfIslands::numIslandsDFS(grid3a) << "\n";
    
    // All land
    vector<string> test3b = {"111", "111", "111"};
    vector<vector<char>> grid3b = TestUtils::createGrid(test3b);
    cout << "All land: " << NumberOfIslands::numIslandsDFS(grid3b) << "\n";
    
    // Single cell
    vector<string> test3c = {"1"};
    vector<vector<char>> grid3c = TestUtils::createGrid(test3c);
    cout << "Single land cell: " << NumberOfIslands::numIslandsDFS(grid3c) << "\n";
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. Algorithm Choice:
   - DFS: More intuitive, uses recursion stack
   - BFS: Level-by-level, uses queue, better for shortest path
   - Union-Find: Good for dynamic connectivity, more complex

2. Space Optimization:
   - Modify grid in-place vs separate visited array
   - Trade-off between space and preserving original data

3. Time Complexity Analysis:
   - All approaches: O(M × N) where M = rows, N = columns
   - Each cell is visited at most once
   - DFS recursive: O(M × N) space for recursion stack in worst case

4. Edge Cases to Consider:
   - Empty grid
   - Single cell (land/water)
   - All land or all water
   - Very large grids (stack overflow in recursive DFS)

COMMON MISTAKES TO AVOID:
1. Not checking bounds properly
2. Forgetting to mark cells as visited
3. Stack overflow in recursive DFS for large grids
4. Not handling empty grid case
5. Modifying grid when preservation is required

RELATED PROBLEMS:
1. Max Area of Island (LeetCode 695)
2. Number of Distinct Islands (LeetCode 694)
3. Number of Closed Islands (LeetCode 1254)
4. Surrounded Regions (LeetCode 130)
5. Pacific Atlantic Water Flow (LeetCode 417)

REAL-WORLD APPLICATIONS:
1. Image Processing (connected components)
2. Geographic Information Systems (land mass analysis)
3. Network Analysis (connected components)
4. Game Development (flood fill, territory marking)
5. Social Network Analysis (community detection)
*/
