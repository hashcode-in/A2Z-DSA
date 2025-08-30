/*
PROBLEM: Swim in Rising Water
DIFFICULTY: Hard
COMPANIES: Google, Amazon, Microsoft, ByteDance
LEETCODE: https://leetcode.com/problems/swim-in-rising-water/

PROBLEM STATEMENT:
You are given an n x n integer matrix grid where each value grid[i][j] represents the elevation at that point (i, j).

The rain starts to fall. At time t, the depth of the water everywhere is t. You can swim from a square to another 4-directionally adjacent square if and only if the elevation of both squares individually is at most t. You can swim infinite distances in zero time. Of course, you must stay within the boundaries of the grid during your swim.

Return the least time until you can reach the bottom right square (n-1, n-1) if you start at the top left square (0, 0).

Example 1:
Input: grid = [[0,2],[1,3]]
Output: 3
Explanation:
At time 0, you are at position (0,0).
You cannot go anywhere else because 4-directionally adjacent neighbors have a higher elevation than t = 0.
You cannot reach point (1,1) until time 3.
When the depth of water is 3, we can swim anywhere inside the grid.

Example 2:
Input: grid = [[0,1,2,3,4],[24,23,22,21,5],[12,13,14,15,16],[11,17,18,19,20],[10,9,8,7,6]]
Output: 16
Explanation: The final route is shown in the grid below.
We need to wait until time 16 so that (0,0) and (4,4) are connected.

APPROACH & INTUITION:
This problem can be approached in several ways:

1. Binary Search + BFS/DFS:
   - Binary search on the time t
   - For each time t, use BFS/DFS to check if we can reach (n-1, n-1) from (0, 0)
   - The minimum time that allows us to reach the destination is our answer

2. Dijkstra's Algorithm:
   - Treat the grid as a graph where each cell is a node
   - The weight of an edge between two cells is the maximum elevation of those cells
   - Use Dijkstra's algorithm to find the shortest path from (0, 0) to (n-1, n-1)
   - The weight of this path is our answer

3. Union-Find (Disjoint Set):
   - Sort all cells by their elevation
   - Process cells from lowest to highest elevation
   - Use Union-Find to track connected components
   - When (0, 0) and (n-1, n-1) become connected, the current elevation is our answer

The key insight is that we can swim from one cell to another only if both cells have elevations at most t. This means the limiting factor for swimming between two cells is the maximum elevation of those cells.

TIME COMPLEXITY:
- Time Complexity: O(n² log n) where n is the size of the grid
- Space Complexity: O(n²) for storing the grid and the data structures used in our algorithms

SDE II INTERVIEW FOCUS:
- Understanding graph-based approaches to grid problems
- Binary search applications for optimization problems
- Dijkstra's algorithm for finding shortest paths with weights
- Union-Find for tracking connected components
*/

#include <bits/stdc++.h>
using namespace std;

class SwimInRisingWater {
private:
    // Directions: up, right, down, left
    static const vector<pair<int, int>> directions;
    
    // Check if a cell is valid
    static bool isValid(int row, int col, int n) {
        return row >= 0 && row < n && col >= 0 && col < n;
    }
    
    // DisjointSet data structure for Union-Find approach
    class DisjointSet {
    private:
        vector<int> parent;
        vector<int> rank;
        
    public:
        DisjointSet(int n) {
            parent.resize(n);
            rank.resize(n, 0);
            
            // Initialize each node as its own parent
            for (int i = 0; i < n; i++) {
                parent[i] = i;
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
        }
        
        // Check if two elements are in the same set
        bool isConnected(int x, int y) {
            return find(x) == find(y);
        }
    };
    
public:
    // APPROACH 1: Binary Search + BFS
    static int swimInWater_BinarySearch(vector<vector<int>>& grid) {
        int n = grid.size();
        
        // Define the search space for binary search
        int left = grid[0][0]; // Minimum possible time
        int right = n * n - 1;  // Maximum possible time (maximum elevation in grid)
        
        while (left < right) {
            int mid = left + (right - left) / 2;
            
            // Check if we can reach the bottom right at time mid
            if (canReach(grid, mid)) {
                right = mid; // Try to find a smaller time
            } else {
                left = mid + 1; // Need more time
            }
        }
        
        return left;
    }
    
    // Helper function to check if we can reach (n-1, n-1) at time t
    static bool canReach(const vector<vector<int>>& grid, int t) {
        int n = grid.size();
        vector<vector<bool>> visited(n, vector<bool>(n, false));
        
        // BFS
        queue<pair<int, int>> q;
        
        // Start from (0, 0) if its elevation is at most t
        if (grid[0][0] <= t) {
            q.push({0, 0});
            visited[0][0] = true;
        }
        
        while (!q.empty()) {
            auto [row, col] = q.front();
            q.pop();
            
            // Check if we've reached the destination
            if (row == n - 1 && col == n - 1) {
                return true;
            }
            
            // Explore neighbors
            for (const auto& [dr, dc] : directions) {
                int newRow = row + dr;
                int newCol = col + dc;
                
                if (isValid(newRow, newCol, n) && !visited[newRow][newCol] && grid[newRow][newCol] <= t) {
                    q.push({newRow, newCol});
                    visited[newRow][newCol] = true;
                }
            }
        }
        
        return false;
    }
    
    // APPROACH 2: Dijkstra's Algorithm
    static int swimInWater_Dijkstra(vector<vector<int>>& grid) {
        int n = grid.size();
        
        // Priority queue for Dijkstra's algorithm
        // Min heap of (max elevation, row, col)
        priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<tuple<int, int, int>>> pq;
        
        // Visited array
        vector<vector<bool>> visited(n, vector<bool>(n, false));
        
        // Start from (0, 0)
        pq.push({grid[0][0], 0, 0});
        visited[0][0] = true;
        
        while (!pq.empty()) {
            auto [elevation, row, col] = pq.top();
            pq.pop();
            
            // If we've reached the destination, return the elevation
            if (row == n - 1 && col == n - 1) {
                return elevation;
            }
            
            // Explore neighbors
            for (const auto& [dr, dc] : directions) {
                int newRow = row + dr;
                int newCol = col + dc;
                
                if (isValid(newRow, newCol, n) && !visited[newRow][newCol]) {
                    // The maximum elevation we need is the max of current elevation and the neighbor's elevation
                    int newElevation = max(elevation, grid[newRow][newCol]);
                    
                    pq.push({newElevation, newRow, newCol});
                    visited[newRow][newCol] = true;
                }
            }
        }
        
        return -1; // Should never reach here for valid input
    }
    
    // APPROACH 3: Union-Find
    static int swimInWater_UnionFind(vector<vector<int>>& grid) {
        int n = grid.size();
        
        // Create a list of cells sorted by elevation
        vector<tuple<int, int, int>> cells; // (elevation, row, col)
        
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                cells.push_back({grid[i][j], i, j});
            }
        }
        
        // Sort cells by elevation (ascending)
        sort(cells.begin(), cells.end());
        
        // Initialize DisjointSet
        DisjointSet ds(n * n);
        
        // Process cells from lowest to highest elevation
        for (const auto& [elevation, row, col] : cells) {
            // Connect this cell to its valid neighbors with lower or equal elevation
            for (const auto& [dr, dc] : directions) {
                int newRow = row + dr;
                int newCol = col + dc;
                
                if (isValid(newRow, newCol, n) && grid[newRow][newCol] <= elevation) {
                    ds.unionSets(row * n + col, newRow * n + newCol);
                }
            }
            
            // Check if (0, 0) and (n-1, n-1) are connected
            if (ds.isConnected(0, n * n - 1)) {
                return elevation;
            }
        }
        
        return -1; // Should never reach here for valid input
    }
    
    // VARIATION 1: Find the path with minimum time
    static vector<pair<int, int>> findMinTimePath(vector<vector<int>>& grid) {
        int n = grid.size();
        
        // Priority queue for Dijkstra's algorithm
        // Min heap of (max elevation, row, col)
        priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<tuple<int, int, int>>> pq;
        
        // Visited array and parent array to reconstruct the path
        vector<vector<bool>> visited(n, vector<bool>(n, false));
        vector<vector<pair<int, int>>> parent(n, vector<pair<int, int>>(n, {-1, -1}));
        
        // Start from (0, 0)
        pq.push({grid[0][0], 0, 0});
        visited[0][0] = true;
        
        while (!pq.empty()) {
            auto [elevation, row, col] = pq.top();
            pq.pop();
            
            // If we've reached the destination, reconstruct the path
            if (row == n - 1 && col == n - 1) {
                vector<pair<int, int>> path;
                int r = n - 1, c = n - 1;
                
                // Reconstruct the path
                while (r != -1 && c != -1) {
                    path.push_back({r, c});
                    auto [pr, pc] = parent[r][c];
                    r = pr;
                    c = pc;
                }
                
                // Reverse the path to get it from start to end
                reverse(path.begin(), path.end());
                return path;
            }
            
            // Explore neighbors
            for (const auto& [dr, dc] : directions) {
                int newRow = row + dr;
                int newCol = col + dc;
                
                if (isValid(newRow, newCol, n) && !visited[newRow][newCol]) {
                    // The maximum elevation we need is the max of current elevation and the neighbor's elevation
                    int newElevation = max(elevation, grid[newRow][newCol]);
                    
                    pq.push({newElevation, newRow, newCol});
                    visited[newRow][newCol] = true;
                    parent[newRow][newCol] = {row, col};
                }
            }
        }
        
        return {}; // Should never reach here for valid input
    }
    
    // VARIATION 2: Find all possible paths with minimum time
    static vector<vector<pair<int, int>>> findAllMinTimePaths(vector<vector<int>>& grid) {
        int n = grid.size();
        int minTime = swimInWater_Dijkstra(grid); // Find minimum time
        
        // Use BFS to find all paths with the minimum time
        queue<vector<pair<int, int>>> q; // Queue of paths
        vector<vector<pair<int, int>>> result;
        
        // Start from (0, 0)
        q.push({{0, 0}});
        
        while (!q.empty()) {
            vector<pair<int, int>> path = q.front();
            q.pop();
            
            auto [row, col] = path.back();
            
            // If we've reached the destination, add this path to the result
            if (row == n - 1 && col == n - 1) {
                result.push_back(path);
                continue;
            }
            
            // Explore neighbors
            for (const auto& [dr, dc] : directions) {
                int newRow = row + dr;
                int newCol = col + dc;
                
                if (isValid(newRow, newCol, n)) {
                    // Check if using this neighbor would exceed the minimum time
                    int maxElevation = 0;
                    for (const auto& [r, c] : path) {
                        maxElevation = max(maxElevation, grid[r][c]);
                    }
                    maxElevation = max(maxElevation, grid[newRow][newCol]);
                    
                    if (maxElevation <= minTime) {
                        // Check if this cell is already in the path (avoid cycles)
                        bool inPath = false;
                        for (const auto& [r, c] : path) {
                            if (r == newRow && c == newCol) {
                                inPath = true;
                                break;
                            }
                        }
                        
                        if (!inPath) {
                            vector<pair<int, int>> newPath = path;
                            newPath.push_back({newRow, newCol});
                            q.push(newPath);
                        }
                    }
                }
            }
        }
        
        return result;
    }
    
    // VARIATION 3: Find the minimum time if we can change one cell's elevation
    static int minTimeWithOneChange(vector<vector<int>>& grid) {
        int n = grid.size();
        int originalMinTime = swimInWater_Dijkstra(grid);
        int improvedMinTime = originalMinTime;
        
        // Try changing each cell's elevation to 0
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                // Skip cells that are already at elevation 0
                if (grid[i][j] == 0) {
                    continue;
                }
                
                // Temporarily change this cell's elevation to 0
                int originalElevation = grid[i][j];
                grid[i][j] = 0;
                
                // Calculate the new minimum time
                int newMinTime = swimInWater_Dijkstra(grid);
                improvedMinTime = min(improvedMinTime, newMinTime);
                
                // Restore the original elevation
                grid[i][j] = originalElevation;
            }
        }
        
        return improvedMinTime;
    }
};

// Initialize the directions
const vector<pair<int, int>> SwimInRisingWater::directions = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};

// Test cases
int main() {
    cout << "=== SWIM IN RISING WATER ===\n\n";
    
    // Test Case 1: Basic example
    cout << "Test Case 1: Basic example\n";
    vector<vector<int>> grid1 = {{0, 2}, {1, 3}};
    
    cout << "Grid:\n";
    for (const auto& row : grid1) {
        for (int cell : row) {
            cout << cell << " ";
        }
        cout << endl;
    }
    
    int result1_binarySearch = SwimInRisingWater::swimInWater_BinarySearch(grid1);
    int result1_dijkstra = SwimInRisingWater::swimInWater_Dijkstra(grid1);
    int result1_unionFind = SwimInRisingWater::swimInWater_UnionFind(grid1);
    
    cout << "Minimum time (Binary Search): " << result1_binarySearch << endl;
    cout << "Minimum time (Dijkstra): " << result1_dijkstra << endl;
    cout << "Minimum time (Union-Find): " << result1_unionFind << endl;
    
    // Test Case 2: Larger example
    cout << "\nTest Case 2: Larger example\n";
    vector<vector<int>> grid2 = {
        {0, 1, 2, 3, 4},
        {24, 23, 22, 21, 5},
        {12, 13, 14, 15, 16},
        {11, 17, 18, 19, 20},
        {10, 9, 8, 7, 6}
    };
    
    cout << "Grid (5x5):\n";
    for (const auto& row : grid2) {
        for (int cell : row) {
            cout << cell << " ";
        }
        cout << endl;
    }
    
    int result2 = SwimInRisingWater::swimInWater_Dijkstra(grid2);
    cout << "Minimum time: " << result2 << endl;
    
    // Test Case 3: Find minimum time path
    cout << "\nTest Case 3: Find minimum time path\n";
    vector<vector<int>> grid3 = {{0, 2}, {1, 3}};
    
    cout << "Grid:\n";
    for (const auto& row : grid3) {
        for (int cell : row) {
            cout << cell << " ";
        }
        cout << endl;
    }
    
    vector<pair<int, int>> path3 = SwimInRisingWater::findMinTimePath(grid3);
    
    cout << "Minimum time path: ";
    for (const auto& [row, col] : path3) {
        cout << "(" << row << "," << col << ") ";
    }
    cout << endl;
    
    // Test Case 4: Minimum time with one change
    cout << "\nTest Case 4: Minimum time with one change\n";
    vector<vector<int>> grid4 = {{0, 2}, {1, 3}};
    
    cout << "Grid:\n";
    for (const auto& row : grid4) {
        for (int cell : row) {
            cout << cell << " ";
        }
        cout << endl;
    }
    
    int result4 = SwimInRisingWater::minTimeWithOneChange(grid4);
    cout << "Minimum time with one change: " << result4 << endl;
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. Problem Modeling:
   - Understanding how to model the problem as a graph with weighted edges
   - Recognizing the importance of the maximum elevation along a path
   - Identifying the problem as a minimax path problem

2. Algorithm Selection:
   - Binary Search + BFS/DFS: Good for optimization problems with a clear search space
   - Dijkstra's Algorithm: Efficient for finding shortest paths with weights
   - Union-Find: Effective for tracking connected components as we add edges

3. Implementation Details:
   - Handling the 4-directional movement
   - Efficiently checking if a path is valid at a given time
   - Calculating the maximum elevation along a path

4. Edge Cases:
   - Grid with only one cell
   - Grids where the optimal path involves moving away from the destination temporarily
   - Grids with multiple optimal paths

5. Variations and Extensions:
   - Finding the actual path with minimum time
   - Calculating the improvement if we can change one cell's elevation
   - Finding all possible paths with the minimum time

COMMON MISTAKES TO AVOID:
1. Not handling the case where we need to consider the maximum elevation along a path
2. Incorrectly implementing the binary search boundaries
3. Not considering that we might need to visit cells with higher elevations first in some cases
4. Failing to check visited cells, leading to infinite loops
5. Not considering that the starting cell (0,0) and ending cell (n-1,n-1) also have elevations

RELATED PROBLEMS:
1. Path With Maximum Minimum Value
2. Path With Minimum Effort
3. Network Delay Time
4. Cheapest Flights Within K Stops
5. Minimum Height Trees
*/
