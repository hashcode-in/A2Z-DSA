/*
PROBLEM: Number of Islands II
DIFFICULTY: Hard
COMPANIES: Amazon, Google, Microsoft, Facebook
LEETCODE: https://leetcode.com/problems/number-of-islands-ii/

PROBLEM STATEMENT:
You are given an m x n binary matrix grid. Initially, all the cells of the grid are water cells (with value 0).

We perform a sequence of operations on the grid, where each operation adds a land cell (with value 1) at position (r, c). After each operation, return the number of islands in the grid. An island is a 4-directionally connected group of 1's not connected to any other 1's.

Example 1:
Input: m = 3, n = 3, positions = [[0,0], [0,1], [1,2], [2,1]]
Output: [1, 1, 2, 3]
Explanation:
Initially, the grid is empty with all 0's.
Operation #1: addLand(0, 0) turns the water at grid[0][0] into a land. We have 1 island.
Operation #2: addLand(0, 1) turns the water at grid[0][1] into a land. We still have 1 island.
Operation #3: addLand(1, 2) turns the water at grid[1][2] into a land. We have 2 islands.
Operation #4: addLand(2, 1) turns the water at grid[2][1] into a land. We have 3 islands.

Example 2:
Input: m = 1, n = 1, positions = [[0,0]]
Output: [1]

APPROACH & INTUITION:
This is a dynamic version of the classic "Number of Islands" problem, where we need to handle adding land cells one by one and tracking the number of islands at each step. This is a perfect application for the Disjoint Set (Union-Find) data structure:

1. Initially, all cells are water, so there are 0 islands.
2. For each position where we add land:
   a. Create a new set for this position (initially, this creates a new island).
   b. Check the 4 adjacent cells (up, down, left, right).
   c. If any adjacent cell is land, union the current position with that cell.
   d. Each union operation potentially merges two islands into one.
3. After processing each position, count the number of distinct sets (islands).

The key insight is that Union-Find allows us to efficiently track connected components (islands) as we add new land cells.

TIME COMPLEXITY:
- Time Complexity: O(k * α(m*n)), where k is the number of operations, m*n is the size of the grid, and α is the inverse Ackermann function (which is practically constant).
- Space Complexity: O(m*n) for the disjoint set data structure.

SDE II INTERVIEW FOCUS:
- Understanding how to model the problem using Disjoint Set
- Efficiently implementing the Union-Find operations
- Correctly handling grid coordinates and 4-directional connectivity
- Optimizing the island counting process
*/

#include <bits/stdc++.h>
using namespace std;

class NumberOfIslandsII {
private:
    // Disjoint Set (Union-Find) data structure
    class DisjointSet {
    private:
        vector<int> parent;
        vector<int> rank;
        int count; // Number of distinct sets (islands)
        
    public:
        DisjointSet(int n) {
            parent.resize(n);
            rank.resize(n, 0);
            count = 0;
            
            // Initialize parent to -1 (not yet land)
            fill(parent.begin(), parent.end(), -1);
        }
        
        // Make a new set (when adding a new land cell)
        void makeSet(int x) {
            if (parent[x] == -1) {
                parent[x] = x;
                count++; // Increment island count
            }
        }
        
        // Find the representative (or root) of the set that includes x
        int find(int x) {
            if (parent[x] != x) {
                parent[x] = find(parent[x]); // Path compression
            }
            return parent[x];
        }
        
        // Union by rank: Attach smaller rank tree under root of higher rank tree
        void unionSets(int x, int y) {
            int rootX = find(x);
            int rootY = find(y);
            
            if (rootX == rootY) {
                return; // Already in the same set
            }
            
            // Union by rank
            if (rank[rootX] < rank[rootY]) {
                parent[rootX] = rootY;
            } else if (rank[rootX] > rank[rootY]) {
                parent[rootY] = rootX;
            } else {
                parent[rootY] = rootX;
                rank[rootX]++;
            }
            
            count--; // Decrement island count when two islands merge
        }
        
        // Get the number of distinct sets (islands)
        int getCount() const {
            return count;
        }
        
        // Check if a position is land
        bool isLand(int x) const {
            return parent[x] != -1;
        }
    };
    
public:
    // APPROACH 1: Using Disjoint Set
    static vector<int> numIslands2(int m, int n, vector<vector<int>>& positions) {
        DisjointSet ds(m * n);
        vector<int> result;
        vector<vector<bool>> grid(m, vector<bool>(n, false)); // Track land cells
        
        // Define the 4 directions: up, right, down, left
        int dx[] = {-1, 0, 1, 0};
        int dy[] = {0, 1, 0, -1};
        
        for (const auto& position : positions) {
            int row = position[0];
            int col = position[1];
            
            // Skip if this position is already land
            if (grid[row][col]) {
                result.push_back(ds.getCount());
                continue;
            }
            
            // Mark as land
            grid[row][col] = true;
            
            // Convert 2D position to 1D index
            int index = row * n + col;
            
            // Make a new set for this position
            ds.makeSet(index);
            
            // Check all 4 adjacent cells
            for (int i = 0; i < 4; i++) {
                int newRow = row + dx[i];
                int newCol = col + dy[i];
                
                // Check if the adjacent cell is valid and is land
                if (newRow >= 0 && newRow < m && newCol >= 0 && newCol < n && grid[newRow][newCol]) {
                    int newIndex = newRow * n + newCol;
                    ds.unionSets(index, newIndex);
                }
            }
            
            // Add the current count to the result
            result.push_back(ds.getCount());
        }
        
        return result;
    }
    
    // APPROACH 2: Using BFS for island counting
    static vector<int> numIslands2BFS(int m, int n, vector<vector<int>>& positions) {
        vector<vector<int>> grid(m, vector<int>(n, 0)); // 0: water, 1: land
        vector<int> result;
        
        // Define the 4 directions: up, right, down, left
        int dx[] = {-1, 0, 1, 0};
        int dy[] = {0, 1, 0, -1};
        
        for (const auto& position : positions) {
            int row = position[0];
            int col = position[1];
            
            // Skip if this position is already land
            if (grid[row][col] == 1) {
                result.push_back(countIslandsBFS(grid, m, n));
                continue;
            }
            
            // Mark as land
            grid[row][col] = 1;
            
            // Count islands after adding this land cell
            result.push_back(countIslandsBFS(grid, m, n));
        }
        
        return result;
    }
    
    // Helper function to count islands using BFS
    static int countIslandsBFS(const vector<vector<int>>& grid, int m, int n) {
        vector<vector<bool>> visited(m, vector<bool>(n, false));
        int count = 0;
        
        // Define the 4 directions: up, right, down, left
        int dx[] = {-1, 0, 1, 0};
        int dy[] = {0, 1, 0, -1};
        
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1 && !visited[i][j]) {
                    count++;
                    
                    // BFS
                    queue<pair<int, int>> q;
                    q.push({i, j});
                    visited[i][j] = true;
                    
                    while (!q.empty()) {
                        auto [row, col] = q.front();
                        q.pop();
                        
                        for (int dir = 0; dir < 4; dir++) {
                            int newRow = row + dx[dir];
                            int newCol = col + dy[dir];
                            
                            if (newRow >= 0 && newRow < m && newCol >= 0 && newCol < n &&
                                grid[newRow][newCol] == 1 && !visited[newRow][newCol]) {
                                visited[newRow][newCol] = true;
                                q.push({newRow, newCol});
                            }
                        }
                    }
                }
            }
        }
        
        return count;
    }
    
    // VARIATION 1: Find the maximum number of islands at any point
    static int maxIslands(int m, int n, vector<vector<int>>& positions) {
        vector<int> islandCounts = numIslands2(m, n, positions);
        
        if (islandCounts.empty()) {
            return 0;
        }
        
        return *max_element(islandCounts.begin(), islandCounts.end());
    }
    
    // VARIATION 2: Find operations that create new islands
    static vector<int> operationsCreatingNewIslands(int m, int n, vector<vector<int>>& positions) {
        vector<int> islandCounts = numIslands2(m, n, positions);
        vector<int> result;
        
        // The first operation always creates a new island
        if (!islandCounts.empty()) {
            result.push_back(0);
        }
        
        // Check if the number of islands increases after each operation
        for (int i = 1; i < islandCounts.size(); i++) {
            if (islandCounts[i] > islandCounts[i - 1]) {
                result.push_back(i);
            }
        }
        
        return result;
    }
    
    // VARIATION 3: Find operations that merge islands
    static vector<int> operationsMergingIslands(int m, int n, vector<vector<int>>& positions) {
        DisjointSet ds(m * n);
        vector<int> result;
        vector<vector<bool>> grid(m, vector<bool>(n, false)); // Track land cells
        
        // Define the 4 directions: up, right, down, left
        int dx[] = {-1, 0, 1, 0};
        int dy[] = {0, 1, 0, -1};
        
        for (int opIndex = 0; opIndex < positions.size(); opIndex++) {
            int row = positions[opIndex][0];
            int col = positions[opIndex][1];
            
            // Skip if this position is already land
            if (grid[row][col]) {
                continue;
            }
            
            // Mark as land
            grid[row][col] = true;
            
            // Convert 2D position to 1D index
            int index = row * n + col;
            
            // Make a new set for this position
            int countBefore = ds.getCount();
            ds.makeSet(index);
            
            // Count adjacent land cells
            int adjacentLand = 0;
            
            // Check all 4 adjacent cells
            for (int i = 0; i < 4; i++) {
                int newRow = row + dx[i];
                int newCol = col + dy[i];
                
                // Check if the adjacent cell is valid and is land
                if (newRow >= 0 && newRow < m && newCol >= 0 && newCol < n && grid[newRow][newCol]) {
                    adjacentLand++;
                    int newIndex = newRow * n + newCol;
                    ds.unionSets(index, newIndex);
                }
            }
            
            // If this operation merged islands (countBefore + 1 - countAfter > 1)
            int countAfter = ds.getCount();
            if (countBefore + 1 - countAfter > 0) {
                result.push_back(opIndex);
            }
        }
        
        return result;
    }
};

// Test cases
int main() {
    cout << "=== NUMBER OF ISLANDS II ===\n\n";
    
    // Test Case 1: Basic example
    cout << "Test Case 1: Basic example\n";
    vector<vector<int>> positions1 = {{0, 0}, {0, 1}, {1, 2}, {2, 1}};
    int m1 = 3, n1 = 3;
    
    cout << "Grid size: " << m1 << "x" << n1 << endl;
    cout << "Operations: ";
    for (const auto& pos : positions1) {
        cout << "(" << pos[0] << "," << pos[1] << ") ";
    }
    cout << endl;
    
    vector<int> result1_unionFind = NumberOfIslandsII::numIslands2(m1, n1, positions1);
    
    cout << "Number of islands after each operation (Union-Find): ";
    for (int count : result1_unionFind) {
        cout << count << " ";
    }
    cout << endl;
    
    vector<int> result1_bfs = NumberOfIslandsII::numIslands2BFS(m1, n1, positions1);
    
    cout << "Number of islands after each operation (BFS): ";
    for (int count : result1_bfs) {
        cout << count << " ";
    }
    cout << endl;
    
    // Test Case 2: Single cell grid
    cout << "\nTest Case 2: Single cell grid\n";
    vector<vector<int>> positions2 = {{0, 0}};
    int m2 = 1, n2 = 1;
    
    cout << "Grid size: " << m2 << "x" << n2 << endl;
    cout << "Operations: ";
    for (const auto& pos : positions2) {
        cout << "(" << pos[0] << "," << pos[1] << ") ";
    }
    cout << endl;
    
    vector<int> result2 = NumberOfIslandsII::numIslands2(m2, n2, positions2);
    
    cout << "Number of islands after each operation: ";
    for (int count : result2) {
        cout << count << " ";
    }
    cout << endl;
    
    // Test Case 3: Duplicate operations
    cout << "\nTest Case 3: Duplicate operations\n";
    vector<vector<int>> positions3 = {{0, 0}, {0, 1}, {0, 0}, {1, 1}};
    int m3 = 2, n3 = 2;
    
    cout << "Grid size: " << m3 << "x" << n3 << endl;
    cout << "Operations: ";
    for (const auto& pos : positions3) {
        cout << "(" << pos[0] << "," << pos[1] << ") ";
    }
    cout << endl;
    
    vector<int> result3 = NumberOfIslandsII::numIslands2(m3, n3, positions3);
    
    cout << "Number of islands after each operation: ";
    for (int count : result3) {
        cout << count << " ";
    }
    cout << endl;
    
    // Test Case 4: Maximum number of islands
    cout << "\nTest Case 4: Maximum number of islands\n";
    vector<vector<int>> positions4 = {{0, 0}, {1, 1}, {0, 1}, {1, 0}, {1, 2}, {2, 1}, {3, 3}};
    int m4 = 4, n4 = 4;
    
    cout << "Grid size: " << m4 << "x" << n4 << endl;
    cout << "Operations: ";
    for (const auto& pos : positions4) {
        cout << "(" << pos[0] << "," << pos[1] << ") ";
    }
    cout << endl;
    
    int maxIslands4 = NumberOfIslandsII::maxIslands(m4, n4, positions4);
    cout << "Maximum number of islands at any point: " << maxIslands4 << endl;
    
    // Test Case 5: Operations creating new islands
    cout << "\nTest Case 5: Operations creating new islands\n";
    vector<vector<int>> positions5 = {{0, 0}, {0, 1}, {1, 2}, {1, 1}, {2, 1}};
    int m5 = 3, n5 = 3;
    
    cout << "Grid size: " << m5 << "x" << n5 << endl;
    cout << "Operations: ";
    for (const auto& pos : positions5) {
        cout << "(" << pos[0] << "," << pos[1] << ") ";
    }
    cout << endl;
    
    vector<int> creatingOps5 = NumberOfIslandsII::operationsCreatingNewIslands(m5, n5, positions5);
    
    cout << "Operations creating new islands (0-indexed): ";
    for (int op : creatingOps5) {
        cout << op << " ";
    }
    cout << endl;
    
    // Test Case 6: Operations merging islands
    cout << "\nTest Case 6: Operations merging islands\n";
    vector<vector<int>> positions6 = {{0, 0}, {1, 1}, {0, 2}, {2, 0}, {1, 0}};
    int m6 = 3, n6 = 3;
    
    cout << "Grid size: " << m6 << "x" << n6 << endl;
    cout << "Operations: ";
    for (const auto& pos : positions6) {
        cout << "(" << pos[0] << "," << pos[1] << ") ";
    }
    cout << endl;
    
    vector<int> mergingOps6 = NumberOfIslandsII::operationsMergingIslands(m6, n6, positions6);
    
    cout << "Operations merging islands (0-indexed): ";
    for (int op : mergingOps6) {
        cout << op << " ";
    }
    cout << endl;
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. Disjoint Set Applications:
   - Why Union-Find is particularly well-suited for this dynamic island problem
   - How to track connected components efficiently
   - Union by rank/size optimization and path compression

2. Algorithm Comparison:
   - Union-Find vs BFS/DFS approaches
   - Time complexity analysis: O(k * α(m*n)) for Union-Find vs O(k * m * n) for BFS/DFS
   - Space complexity considerations

3. Implementation Details:
   - Handling grid coordinates and 1D/2D conversions
   - Efficiently checking adjacent cells
   - Dealing with duplicate operations (adding land to an existing land cell)

4. Edge Cases:
   - Empty grid
   - Single cell grid
   - Duplicate operations (adding land to the same cell multiple times)
   - Operations that create islands vs operations that merge islands

5. Variations and Extensions:
   - Finding the maximum number of islands at any point
   - Identifying operations that create new islands or merge existing ones
   - Handling dynamic removal of land cells

COMMON MISTAKES TO AVOID:
1. Not properly handling duplicate operations (adding land to an already land cell)
2. Incorrect 2D to 1D index conversion
3. Not checking boundary conditions when exploring adjacent cells
4. Inefficient counting of islands (recounting the entire grid after each operation)
5. Forgetting to update the count when merging islands

RELATED PROBLEMS:
1. Number of Islands (static version)
2. Number of Connected Components in an Undirected Graph
3. Surrounded Regions
4. Most Stones Removed with Same Row or Column
5. Making A Large Island
*/
