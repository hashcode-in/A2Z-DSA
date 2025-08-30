/*
PROBLEM: Making a Large Island
DIFFICULTY: Hard
COMPANIES: Amazon, Google, Microsoft
LEETCODE: https://leetcode.com/problems/making-a-large-island/

PROBLEM STATEMENT:
You are given an n x n binary matrix grid. A square grid[i][j] is initially either 0 (water) or 1 (land).

You can change at most one 0 to be 1. Return the size of the largest island in grid after applying this operation.

An island is a 4-directionally connected group of 1s.

Example 1:
Input: grid = [[1,0],[0,1]]
Output: 3
Explanation: Change one 0 to 1 and connect two islands.

Example 2:
Input: grid = [[1,1],[1,0]]
Output: 4
Explanation: Change the 0 to 1 and make the island bigger.

Example 3:
Input: grid = [[1,1],[1,1]]
Output: 4
Explanation: Can't change any 0 to 1, only one island with area = 4.

APPROACH & INTUITION:
This problem involves finding existing islands, calculating their sizes, and then determining which 0 cell, if converted to 1, would create the largest island by potentially connecting multiple existing islands.

Key steps:
1. Identify all existing islands using DFS or BFS and assign a unique ID to each island
2. Calculate the size of each island and store it in a map (island ID -> size)
3. For each 0 cell in the grid:
   a. Check its adjacent cells (up, down, left, right)
   b. Find unique islands that would be connected if this 0 becomes 1
   c. Sum up the sizes of these islands, add 1 (for the cell itself)
   d. Keep track of the maximum island size possible
4. Return the maximum of (largest existing island, largest possible island after changing one 0)

TIME COMPLEXITY:
- Time Complexity: O(n²) where n is the size of the grid
- Space Complexity: O(n²) for storing the island IDs and sizes

SDE II INTERVIEW FOCUS:
- Efficiently handling grid-based problems
- Connected components identification and labeling
- Applying multiple traversals for different purposes
- Handling edge cases (all 1s, all 0s)
*/

#include <bits/stdc++.h>
using namespace std;

class MakingLargeIsland {
private:
    // Directions: up, right, down, left
    static const vector<pair<int, int>> directions;
    
    // Check if a cell is valid
    static bool isValid(int row, int col, int n) {
        return row >= 0 && row < n && col >= 0 && col < n;
    }
    
    // DFS to mark cells with island ID and calculate island size
    static int dfs(vector<vector<int>>& grid, vector<vector<int>>& islandId, int row, int col, int id, int n) {
        if (!isValid(row, col, n) || grid[row][col] == 0 || islandId[row][col] != 0) {
            return 0;
        }
        
        islandId[row][col] = id;
        int size = 1;
        
        for (const auto& [dr, dc] : directions) {
            int newRow = row + dr;
            int newCol = col + dc;
            size += dfs(grid, islandId, newRow, newCol, id, n);
        }
        
        return size;
    }
    
public:
    static const vector<pair<int, int>> directions;
    
    // Main function to find the largest possible island
    static int largestIsland(vector<vector<int>>& grid) {
        int n = grid.size();
        
        // Matrix to store island IDs (0 means not visited)
        vector<vector<int>> islandId(n, vector<int>(n, 0));
        
        // Map to store island sizes
        unordered_map<int, int> islandSize;
        
        // Mark each island with a unique ID and calculate its size
        int id = 1;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1 && islandId[i][j] == 0) {
                    islandSize[id] = dfs(grid, islandId, i, j, id, n);
                    id++;
                }
            }
        }
        
        // Find the maximum island size after changing one 0 to 1
        int maxSize = 0;
        
        // Check each 0 cell
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 0) {
                    // Set to collect unique island IDs
                    unordered_set<int> uniqueIslands;
                    
                    // Check all adjacent cells
                    for (const auto& [dr, dc] : directions) {
                        int newRow = i + dr;
                        int newCol = j + dc;
                        
                        if (isValid(newRow, newCol, n) && islandId[newRow][newCol] > 0) {
                            uniqueIslands.insert(islandId[newRow][newCol]);
                        }
                    }
                    
                    // Calculate combined island size
                    int combinedSize = 1; // 1 for the cell itself
                    for (int island : uniqueIslands) {
                        combinedSize += islandSize[island];
                    }
                    
                    maxSize = max(maxSize, combinedSize);
                }
            }
        }
        
        // If there's no 0 cell, return the size of the grid
        if (maxSize == 0) {
            return n * n;
        }
        
        // Compare with the largest existing island
        for (const auto& [id, size] : islandSize) {
            maxSize = max(maxSize, size);
        }
        
        return maxSize;
    }
    
    // Alternative approach using Disjoint Set
    static int largestIslandWithDisjointSet(vector<vector<int>>& grid) {
        int n = grid.size();
        
        // Create a parent array for disjoint set
        vector<int> parent(n * n + 1, -1);
        vector<int> size(n * n + 1, 0);
        
        // Function to get the index from row and column
        auto getIndex = [n](int row, int col) {
            return row * n + col;
        };
        
        // Find function for disjoint set
        function<int(int)> find = [&](int x) {
            if (parent[x] == -1) {
                return x;
            }
            return parent[x] = find(parent[x]);
        };
        
        // Union function for disjoint set
        auto unionSets = [&](int x, int y) {
            int rootX = find(x);
            int rootY = find(y);
            
            if (rootX == rootY) {
                return;
            }
            
            parent[rootY] = rootX;
            size[rootX] += size[rootY];
        };
        
        // Initialize disjoint set for each land cell
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1) {
                    int index = getIndex(i, j);
                    parent[index] = index;
                    size[index] = 1;
                }
            }
        }
        
        // Connect adjacent land cells
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1) {
                    int index = getIndex(i, j);
                    
                    for (const auto& [dr, dc] : directions) {
                        int newRow = i + dr;
                        int newCol = j + dc;
                        
                        if (isValid(newRow, newCol, n) && grid[newRow][newCol] == 1) {
                            int newIndex = getIndex(newRow, newCol);
                            unionSets(index, newIndex);
                        }
                    }
                }
            }
        }
        
        // Find the maximum island size
        int maxSize = 0;
        
        // Check the size of existing islands
        for (int i = 0; i < n * n; i++) {
            if (parent[i] == i) {
                maxSize = max(maxSize, size[i]);
            }
        }
        
        // Check each 0 cell
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 0) {
                    unordered_set<int> connectedRoots;
                    int combinedSize = 1; // 1 for the cell itself
                    
                    for (const auto& [dr, dc] : directions) {
                        int newRow = i + dr;
                        int newCol = j + dc;
                        
                        if (isValid(newRow, newCol, n) && grid[newRow][newCol] == 1) {
                            int root = find(getIndex(newRow, newCol));
                            if (connectedRoots.find(root) == connectedRoots.end()) {
                                connectedRoots.insert(root);
                                combinedSize += size[root];
                            }
                        }
                    }
                    
                    maxSize = max(maxSize, combinedSize);
                }
            }
        }
        
        return maxSize;
    }
    
    // VARIATION 1: Find all cells that would create the largest island when changed
    static vector<pair<int, int>> bestCellsToChange(vector<vector<int>>& grid) {
        int n = grid.size();
        vector<vector<int>> islandId(n, vector<int>(n, 0));
        unordered_map<int, int> islandSize;
        
        // Mark each island with a unique ID and calculate its size
        int id = 1;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1 && islandId[i][j] == 0) {
                    islandSize[id] = dfs(grid, islandId, i, j, id, n);
                    id++;
                }
            }
        }
        
        int maxSize = 0;
        vector<pair<int, int>> bestCells;
        
        // Check each 0 cell
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 0) {
                    unordered_set<int> uniqueIslands;
                    
                    for (const auto& [dr, dc] : directions) {
                        int newRow = i + dr;
                        int newCol = j + dc;
                        
                        if (isValid(newRow, newCol, n) && islandId[newRow][newCol] > 0) {
                            uniqueIslands.insert(islandId[newRow][newCol]);
                        }
                    }
                    
                    int combinedSize = 1;
                    for (int island : uniqueIslands) {
                        combinedSize += islandSize[island];
                    }
                    
                    if (combinedSize > maxSize) {
                        maxSize = combinedSize;
                        bestCells.clear();
                        bestCells.push_back({i, j});
                    } else if (combinedSize == maxSize) {
                        bestCells.push_back({i, j});
                    }
                }
            }
        }
        
        return bestCells;
    }
    
    // VARIATION 2: Find the maximum island size after changing k cells
    static int largestIslandWithKChanges(vector<vector<int>>& grid, int k) {
        int n = grid.size();
        vector<vector<int>> islandId(n, vector<int>(n, 0));
        unordered_map<int, int> islandSize;
        
        // Mark each island with a unique ID and calculate its size
        int id = 1;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1 && islandId[i][j] == 0) {
                    islandSize[id] = dfs(grid, islandId, i, j, id, n);
                    id++;
                }
            }
        }
        
        // If there are no islands, return min(k, n*n)
        if (islandSize.empty()) {
            return min(k, n * n);
        }
        
        // If k is 0, return the largest existing island
        if (k == 0) {
            int maxExistingSize = 0;
            for (const auto& [id, size] : islandSize) {
                maxExistingSize = max(maxExistingSize, size);
            }
            return maxExistingSize;
        }
        
        // If k >= number of 0 cells, return n*n
        int zeroCells = 0;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 0) {
                    zeroCells++;
                }
            }
        }
        
        if (k >= zeroCells) {
            return n * n;
        }
        
        // For k=1, use the original approach
        if (k == 1) {
            return largestIsland(grid);
        }
        
        // For k>1, this becomes a much more complex problem
        // This is a simplified approach - a full solution would require advanced algorithms
        
        // Calculate potential for each 0 cell
        vector<pair<int, pair<int, int>>> cellPotentials;
        
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 0) {
                    unordered_set<int> uniqueIslands;
                    
                    for (const auto& [dr, dc] : directions) {
                        int newRow = i + dr;
                        int newCol = j + dc;
                        
                        if (isValid(newRow, newCol, n) && islandId[newRow][newCol] > 0) {
                            uniqueIslands.insert(islandId[newRow][newCol]);
                        }
                    }
                    
                    int potential = 1;
                    for (int island : uniqueIslands) {
                        potential += islandSize[island];
                    }
                    
                    cellPotentials.push_back({potential, {i, j}});
                }
            }
        }
        
        // Sort cells by potential (highest first)
        sort(cellPotentials.rbegin(), cellPotentials.rend());
        
        // Simple greedy approach: select k highest potential cells
        // Note: This is not optimal, as changing one cell affects the potential of others
        int totalSize = 0;
        unordered_set<int> affectedIslands;
        
        for (int i = 0; i < min(k, (int)cellPotentials.size()); i++) {
            int row = cellPotentials[i].second.first;
            int col = cellPotentials[i].second.second;
            
            // Identify affected islands
            unordered_set<int> uniqueIslands;
            for (const auto& [dr, dc] : directions) {
                int newRow = row + dr;
                int newCol = col + dc;
                
                if (isValid(newRow, newCol, n) && islandId[newRow][newCol] > 0) {
                    uniqueIslands.insert(islandId[newRow][newCol]);
                }
            }
            
            // Update total size
            if (uniqueIslands.empty()) {
                totalSize += 1; // Isolated cell
            } else {
                for (int island : uniqueIslands) {
                    if (affectedIslands.find(island) == affectedIslands.end()) {
                        totalSize += islandSize[island];
                        affectedIslands.insert(island);
                    }
                }
                totalSize += 1; // The cell itself
            }
        }
        
        // Return the maximum of (largest existing island, total size)
        int maxExistingSize = 0;
        for (const auto& [id, size] : islandSize) {
            if (affectedIslands.find(id) == affectedIslands.end()) {
                maxExistingSize = max(maxExistingSize, size);
            }
        }
        
        return max(maxExistingSize, totalSize);
    }
    
    // VARIATION 3: Find the minimum number of cells to change to connect all islands
    static int minCellsToConnectAllIslands(vector<vector<int>>& grid) {
        int n = grid.size();
        vector<vector<int>> islandId(n, vector<int>(n, 0));
        unordered_map<int, int> islandSize;
        
        // Mark each island with a unique ID and calculate its size
        int id = 1;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1 && islandId[i][j] == 0) {
                    islandSize[id] = dfs(grid, islandId, i, j, id, n);
                    id++;
                }
            }
        }
        
        // If there's 0 or 1 island, no need to connect
        if (islandSize.size() <= 1) {
            return 0;
        }
        
        // Create a graph where nodes are islands and edges are connections with weights
        vector<vector<pair<int, int>>> graph(id);
        
        // Find potential connections between islands
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 0) {
                    unordered_set<int> uniqueIslands;
                    
                    for (const auto& [dr, dc] : directions) {
                        int newRow = i + dr;
                        int newCol = j + dc;
                        
                        if (isValid(newRow, newCol, n) && islandId[newRow][newCol] > 0) {
                            uniqueIslands.insert(islandId[newRow][newCol]);
                        }
                    }
                    
                    // If this cell connects multiple islands, add edges between them
                    if (uniqueIslands.size() > 1) {
                        vector<int> islands(uniqueIslands.begin(), uniqueIslands.end());
                        for (int x = 0; x < islands.size(); x++) {
                            for (int y = x + 1; y < islands.size(); y++) {
                                graph[islands[x]].push_back({islands[y], 1});
                                graph[islands[y]].push_back({islands[x], 1});
                            }
                        }
                    }
                }
            }
        }
        
        // Use Minimum Spanning Tree to find the minimum number of connections
        // We'll use Kruskal's algorithm with Disjoint Set
        
        // First, collect all edges
        vector<tuple<int, int, int>> edges; // (weight, from, to)
        for (int i = 1; i < id; i++) {
            for (const auto& [neighbor, weight] : graph[i]) {
                edges.push_back({weight, i, neighbor});
            }
        }
        
        // Sort edges by weight
        sort(edges.begin(), edges.end());
        
        // Disjoint Set for MST
        vector<int> parent(id, -1);
        
        function<int(int)> find = [&](int x) {
            if (parent[x] == -1) {
                return x;
            }
            return parent[x] = find(parent[x]);
        };
        
        auto unionSets = [&](int x, int y) {
            int rootX = find(x);
            int rootY = find(y);
            
            if (rootX == rootY) {
                return false;
            }
            
            parent[rootY] = rootX;
            return true;
        };
        
        // Apply Kruskal's algorithm
        int mstWeight = 0;
        int edgesAdded = 0;
        
        for (const auto& [weight, from, to] : edges) {
            if (unionSets(from, to)) {
                mstWeight += weight;
                edgesAdded++;
                
                // If we've connected all islands, break
                if (edgesAdded == islandSize.size() - 1) {
                    break;
                }
            }
        }
        
        // If we couldn't connect all islands, return -1
        if (edgesAdded < islandSize.size() - 1) {
            return -1;
        }
        
        return mstWeight;
    }
};

// Initialize the directions
const vector<pair<int, int>> MakingLargeIsland::directions = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};

// Test cases
int main() {
    cout << "=== MAKING A LARGE ISLAND ===\n\n";
    
    // Test Case 1: Basic example
    cout << "Test Case 1: Basic example\n";
    vector<vector<int>> grid1 = {{1, 0}, {0, 1}};
    
    cout << "Grid:\n";
    for (const auto& row : grid1) {
        for (int cell : row) {
            cout << cell << " ";
        }
        cout << endl;
    }
    
    int result1 = MakingLargeIsland::largestIsland(grid1);
    cout << "Largest possible island: " << result1 << endl;
    
    // Test Case 2: Already connected
    cout << "\nTest Case 2: Already connected\n";
    vector<vector<int>> grid2 = {{1, 1}, {1, 1}};
    
    cout << "Grid:\n";
    for (const auto& row : grid2) {
        for (int cell : row) {
            cout << cell << " ";
        }
        cout << endl;
    }
    
    int result2 = MakingLargeIsland::largestIsland(grid2);
    cout << "Largest possible island: " << result2 << endl;
    
    // Test Case 3: Can extend existing island
    cout << "\nTest Case 3: Can extend existing island\n";
    vector<vector<int>> grid3 = {{1, 1}, {1, 0}};
    
    cout << "Grid:\n";
    for (const auto& row : grid3) {
        for (int cell : row) {
            cout << cell << " ";
        }
        cout << endl;
    }
    
    int result3 = MakingLargeIsland::largestIsland(grid3);
    cout << "Largest possible island: " << result3 << endl;
    
    // Test Case 4: Multiple islands
    cout << "\nTest Case 4: Multiple islands\n";
    vector<vector<int>> grid4 = {
        {1, 1, 0, 0, 0},
        {1, 1, 0, 0, 0},
        {0, 0, 0, 1, 1},
        {0, 0, 0, 1, 1},
        {0, 0, 0, 0, 0}
    };
    
    cout << "Grid (5x5):\n";
    for (const auto& row : grid4) {
        for (int cell : row) {
            cout << cell << " ";
        }
        cout << endl;
    }
    
    int result4 = MakingLargeIsland::largestIsland(grid4);
    cout << "Largest possible island: " << result4 << endl;
    
    // Test Case 5: Best cells to change
    cout << "\nTest Case 5: Best cells to change\n";
    vector<vector<int>> grid5 = {
        {1, 1, 0, 0},
        {1, 0, 0, 1},
        {0, 0, 1, 1},
        {0, 1, 1, 0}
    };
    
    cout << "Grid (4x4):\n";
    for (const auto& row : grid5) {
        for (int cell : row) {
            cout << cell << " ";
        }
        cout << endl;
    }
    
    vector<pair<int, int>> bestCells5 = MakingLargeIsland::bestCellsToChange(grid5);
    
    cout << "Best cells to change (row, col): ";
    for (const auto& [row, col] : bestCells5) {
        cout << "(" << row << "," << col << ") ";
    }
    cout << endl;
    
    // Test Case 6: Largest island with k changes
    cout << "\nTest Case 6: Largest island with k changes\n";
    vector<vector<int>> grid6 = {
        {1, 0, 1, 0},
        {0, 0, 0, 0},
        {1, 0, 1, 0},
        {0, 0, 0, 1}
    };
    
    cout << "Grid (4x4):\n";
    for (const auto& row : grid6) {
        for (int cell : row) {
            cout << cell << " ";
        }
        cout << endl;
    }
    
    int k6 = 2;
    int result6 = MakingLargeIsland::largestIslandWithKChanges(grid6, k6);
    cout << "Largest possible island with " << k6 << " changes: " << result6 << endl;
    
    // Test Case 7: Minimum cells to connect all islands
    cout << "\nTest Case 7: Minimum cells to connect all islands\n";
    vector<vector<int>> grid7 = {
        {1, 1, 0, 0},
        {1, 1, 0, 0},
        {0, 0, 1, 1},
        {0, 0, 1, 1}
    };
    
    cout << "Grid (4x4):\n";
    for (const auto& row : grid7) {
        for (int cell : row) {
            cout << cell << " ";
        }
        cout << endl;
    }
    
    int result7 = MakingLargeIsland::minCellsToConnectAllIslands(grid7);
    cout << "Minimum cells to connect all islands: " << result7 << endl;
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. Problem Analysis:
   - Understanding the problem as a graph/grid-based issue
   - Identifying the need to track connected components
   - Recognizing the potential to connect islands by changing 0 cells

2. Algorithm Selection:
   - DFS vs BFS for island identification
   - Disjoint Set advantages for tracking connected components
   - Alternatives like flood fill for island labeling

3. Implementation Details:
   - Efficient island labeling and size calculation
   - Avoiding redundant calculations when checking 0 cells
   - Handling the uniqueness of islands when combining them

4. Edge Cases:
   - Grid with all 1s (already one large island)
   - Grid with all 0s (creating a single cell island)
   - Islands that can't be connected with a single change
   - Multiple optimal solutions (multiple cells that could create the same size island)

5. Variations and Extensions:
   - Finding all cells that would create the largest island
   - Supporting multiple cell changes (k > 1)
   - Finding the minimum number of cells to connect all islands

COMMON MISTAKES TO AVOID:
1. Double-counting island sizes when merging multiple islands
2. Not handling edge cases (all 0s, all 1s)
3. Inefficient island labeling (recalculating for each 0 cell)
4. Incorrectly handling adjacent cells (diagonal connections vs 4-directional)
5. Not considering that the max island might be an existing one (if no 0 cells can improve it)

RELATED PROBLEMS:
1. Number of Islands
2. Surrounded Regions
3. Number of Closed Islands
4. Number of Enclaves
5. Count Sub Islands
*/
