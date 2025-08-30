/*
PROBLEM: Path With Minimum Effort
DIFFICULTY: Medium
COMPANIES: Amazon, Google, Microsoft, Facebook
LEETCODE: https://leetcode.com/problems/path-with-minimum-effort/

PROBLEM STATEMENT:
You are given a 2D grid where each cell has a height value. You start at the top-left cell and want to reach the bottom-right cell.
At each step, you can move to an adjacent cell (4-directionally: up, down, left, right).
The "effort" of a path is defined as the maximum absolute difference in heights between adjacent cells along the path.
Find the minimum effort required to travel from the top-left cell to the bottom-right cell.

Example:
Input: heights = [
    [1, 2, 2],
    [3, 8, 2],
    [5, 3, 5]
]
Output: 2
Explanation: The path [1,2,2,2,5] has a maximum absolute difference of 2 in adjacent cells.
Other paths have a maximum absolute difference of at least 3.

APPROACH & INTUITION:
This is a graph problem where each cell is a vertex, and the weight of an edge between adjacent cells
is the absolute difference in heights. We want to find the path with the minimum maximum edge weight.

We can use Dijkstra's algorithm with a modification:
1. Instead of keeping track of the sum of weights along a path, we keep track of the maximum weight
2. When relaxing edges, we update if the maximum effort to reach a neighbor is less than its current value
3. Use a priority queue to always process the vertex with the minimum effort first

Alternatively, we could use binary search + BFS:
1. Binary search for the minimum effort
2. For each effort value, use BFS to check if there's a path from start to end using only edges with weight <= effort
3. The minimum valid effort is our answer

TIME COMPLEXITY:
- Dijkstra's approach: O(E log V) where E is the number of edges (~ 4*m*n) and V is the number of vertices (m*n)
- Binary search + BFS: O(m*n log MAX_HEIGHT) where MAX_HEIGHT is the maximum height difference

SPACE COMPLEXITY: O(m*n) for both approaches

SDE II INTERVIEW FOCUS:
- Understanding when to use modified versions of standard algorithms
- Different approaches to solve the problem (Dijkstra vs. Binary Search + BFS)
- Analysis of time and space complexity for each approach
- Handling edge cases (e.g., single-cell grid)

VARIATIONS:
1. Find all paths with minimum effort
2. Allow diagonal movements (8-directional)
3. Find paths with constraints (e.g., maximum path length)
*/

#include <bits/stdc++.h>
using namespace std;

class PathWithMinimumEffort {
public:
    // Structure to represent a cell in the grid
    struct Cell {
        int row;
        int col;
        Cell(int r, int c) : row(r), col(c) {}
        
        // Equality operator
        bool operator==(const Cell& other) const {
            return row == other.row && col == other.col;
        }
    };
    
    // APPROACH 1: Dijkstra's Algorithm for Minimum Effort Path
    static int minimumEffortPath(vector<vector<int>>& heights) {
        int rows = heights.size();
        int cols = heights[0].size();
        
        // If grid has only one cell
        if (rows == 1 && cols == 1) {
            return 0;
        }
        
        // Possible 4-directional moves: up, right, down, left
        vector<pair<int, int>> directions = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};
        
        // Initialize effort array with maximum values
        vector<vector<int>> efforts(rows, vector<int>(cols, INT_MAX));
        efforts[0][0] = 0; // Start with 0 effort
        
        // Priority queue: {effort, {row, col}}
        priority_queue<pair<int, pair<int, int>>, vector<pair<int, pair<int, int>>>, greater<>> pq;
        pq.push({0, {0, 0}});
        
        // Dijkstra's algorithm
        while (!pq.empty()) {
            int effort = pq.top().first;
            int row = pq.top().second.first;
            int col = pq.top().second.second;
            pq.pop();
            
            // If we reached the destination
            if (row == rows - 1 && col == cols - 1) {
                return effort;
            }
            
            // If this is an outdated entry with higher effort
            if (effort > efforts[row][col]) {
                continue;
            }
            
            // Try all 4 directions
            for (const auto& dir : directions) {
                int newRow = row + dir.first;
                int newCol = col + dir.second;
                
                // Check if the new cell is valid
                if (newRow >= 0 && newRow < rows && newCol >= 0 && newCol < cols) {
                    // Calculate new effort (maximum absolute difference)
                    int newEffort = max(effort, abs(heights[row][col] - heights[newRow][newCol]));
                    
                    // If we found a path with less effort
                    if (newEffort < efforts[newRow][newCol]) {
                        efforts[newRow][newCol] = newEffort;
                        pq.push({newEffort, {newRow, newCol}});
                    }
                }
            }
        }
        
        // We should never reach here if the grid is connected
        return -1;
    }
    
    // APPROACH 2: Binary Search + BFS
    static int minimumEffortPathBinarySearch(vector<vector<int>>& heights) {
        int rows = heights.size();
        int cols = heights[0].size();
        
        // If grid has only one cell
        if (rows == 1 && cols == 1) {
            return 0;
        }
        
        // Find the minimum and maximum possible efforts
        int left = 0;
        int right = 0;
        
        // Find the maximum possible height difference
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                right = max(right, heights[i][j]);
            }
        }
        
        // Binary search for the minimum effort
        int result = right;
        while (left <= right) {
            int mid = left + (right - left) / 2;
            
            // Check if we can reach the destination with effort <= mid
            if (canReachDestination(heights, mid)) {
                result = mid;
                right = mid - 1; // Try to find a smaller effort
            } else {
                left = mid + 1; // Need more effort
            }
        }
        
        return result;
    }
    
    // Helper function to check if we can reach the destination with a given effort
    static bool canReachDestination(vector<vector<int>>& heights, int maxEffort) {
        int rows = heights.size();
        int cols = heights[0].size();
        
        // Possible 4-directional moves: up, right, down, left
        vector<pair<int, int>> directions = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};
        
        // Initialize visited array
        vector<vector<bool>> visited(rows, vector<bool>(cols, false));
        visited[0][0] = true;
        
        // Queue for BFS
        queue<pair<int, int>> q;
        q.push({0, 0});
        
        // BFS
        while (!q.empty()) {
            int row = q.front().first;
            int col = q.front().second;
            q.pop();
            
            // If we reached the destination
            if (row == rows - 1 && col == cols - 1) {
                return true;
            }
            
            // Try all 4 directions
            for (const auto& dir : directions) {
                int newRow = row + dir.first;
                int newCol = col + dir.second;
                
                // Check if the new cell is valid and not visited
                if (newRow >= 0 && newRow < rows && newCol >= 0 && newCol < cols && !visited[newRow][newCol]) {
                    // Check if the effort is within the limit
                    int effort = abs(heights[row][col] - heights[newRow][newCol]);
                    if (effort <= maxEffort) {
                        visited[newRow][newCol] = true;
                        q.push({newRow, newCol});
                    }
                }
            }
        }
        
        // If we can't reach the destination
        return false;
    }
    
    // VARIATION 1: Find all paths with minimum effort
    static vector<vector<Cell>> allMinimumEffortPaths(vector<vector<int>>& heights) {
        int rows = heights.size();
        int cols = heights[0].size();
        
        // Find the minimum effort
        int minEffort = minimumEffortPath(heights);
        
        // Initialize visited array and results
        vector<vector<bool>> visited(rows, vector<bool>(cols, false));
        vector<vector<Cell>> result;
        vector<Cell> path;
        
        // DFS to find all paths with minimum effort
        path.push_back(Cell(0, 0));
        visited[0][0] = true;
        dfsAllPaths(heights, 0, 0, minEffort, visited, path, result);
        
        return result;
    }
    
    // Helper function for DFS to find all paths with minimum effort
    static void dfsAllPaths(vector<vector<int>>& heights, int row, int col, int maxEffort, 
                           vector<vector<bool>>& visited, vector<Cell>& path, vector<vector<Cell>>& result) {
        int rows = heights.size();
        int cols = heights[0].size();
        
        // If we reached the destination
        if (row == rows - 1 && col == cols - 1) {
            result.push_back(path);
            return;
        }
        
        // Possible 4-directional moves: up, right, down, left
        vector<pair<int, int>> directions = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};
        
        // Try all 4 directions
        for (const auto& dir : directions) {
            int newRow = row + dir.first;
            int newCol = col + dir.second;
            
            // Check if the new cell is valid and not visited
            if (newRow >= 0 && newRow < rows && newCol >= 0 && newCol < cols && !visited[newRow][newCol]) {
                // Check if the effort is within the limit
                int effort = abs(heights[row][col] - heights[newRow][newCol]);
                if (effort <= maxEffort) {
                    // Mark as visited and add to path
                    visited[newRow][newCol] = true;
                    path.push_back(Cell(newRow, newCol));
                    
                    // Recurse
                    dfsAllPaths(heights, newRow, newCol, maxEffort, visited, path, result);
                    
                    // Backtrack
                    path.pop_back();
                    visited[newRow][newCol] = false;
                }
            }
        }
    }
    
    // VARIATION 2: Allow diagonal movements (8-directional)
    static int minimumEffortPath8Directions(vector<vector<int>>& heights) {
        int rows = heights.size();
        int cols = heights[0].size();
        
        // If grid has only one cell
        if (rows == 1 && cols == 1) {
            return 0;
        }
        
        // Possible 8-directional moves: up, up-right, right, down-right, down, down-left, left, up-left
        vector<pair<int, int>> directions = {
            {-1, 0}, {-1, 1}, {0, 1}, {1, 1}, {1, 0}, {1, -1}, {0, -1}, {-1, -1}
        };
        
        // Initialize effort array with maximum values
        vector<vector<int>> efforts(rows, vector<int>(cols, INT_MAX));
        efforts[0][0] = 0; // Start with 0 effort
        
        // Priority queue: {effort, {row, col}}
        priority_queue<pair<int, pair<int, int>>, vector<pair<int, pair<int, int>>>, greater<>> pq;
        pq.push({0, {0, 0}});
        
        // Dijkstra's algorithm
        while (!pq.empty()) {
            int effort = pq.top().first;
            int row = pq.top().second.first;
            int col = pq.top().second.second;
            pq.pop();
            
            // If we reached the destination
            if (row == rows - 1 && col == cols - 1) {
                return effort;
            }
            
            // If this is an outdated entry with higher effort
            if (effort > efforts[row][col]) {
                continue;
            }
            
            // Try all 8 directions
            for (const auto& dir : directions) {
                int newRow = row + dir.first;
                int newCol = col + dir.second;
                
                // Check if the new cell is valid
                if (newRow >= 0 && newRow < rows && newCol >= 0 && newCol < cols) {
                    // Calculate new effort (maximum absolute difference)
                    int newEffort = max(effort, abs(heights[row][col] - heights[newRow][newCol]));
                    
                    // If we found a path with less effort
                    if (newEffort < efforts[newRow][newCol]) {
                        efforts[newRow][newCol] = newEffort;
                        pq.push({newEffort, {newRow, newCol}});
                    }
                }
            }
        }
        
        // We should never reach here if the grid is connected
        return -1;
    }
    
    // VARIATION 3: Minimum effort path with maximum path length constraint
    static int minimumEffortPathWithLengthConstraint(vector<vector<int>>& heights, int maxLength) {
        int rows = heights.size();
        int cols = heights[0].size();
        
        // If grid has only one cell
        if (rows == 1 && cols == 1) {
            return 0;
        }
        
        // If the maximum path length is too short
        if (maxLength < rows + cols - 2) {
            return -1; // Impossible to reach destination
        }
        
        // Possible 4-directional moves: up, right, down, left
        vector<pair<int, int>> directions = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};
        
        // Initialize effort and length arrays
        vector<vector<pair<int, int>>> state(rows, vector<pair<int, int>>(cols, {INT_MAX, INT_MAX}));
        state[0][0] = {0, 0}; // Start with 0 effort and 0 length
        
        // Priority queue: {effort, length, row, col}
        using pqType = tuple<int, int, int, int>;
        priority_queue<pqType, vector<pqType>, greater<>> pq;
        pq.push({0, 0, 0, 0});
        
        // Dijkstra's algorithm with path length constraint
        while (!pq.empty()) {
            auto [effort, length, row, col] = pq.top();
            pq.pop();
            
            // If we reached the destination
            if (row == rows - 1 && col == cols - 1) {
                return effort;
            }
            
            // If this is an outdated entry or exceeds max length
            if (effort > state[row][col].first || length > maxLength) {
                continue;
            }
            
            // Try all 4 directions
            for (const auto& dir : directions) {
                int newRow = row + dir.first;
                int newCol = col + dir.second;
                
                // Check if the new cell is valid
                if (newRow >= 0 && newRow < rows && newCol >= 0 && newCol < cols) {
                    // Calculate new effort and length
                    int newEffort = max(effort, abs(heights[row][col] - heights[newRow][newCol]));
                    int newLength = length + 1;
                    
                    // If we found a path with less effort and within length constraint
                    if (newEffort < state[newRow][newCol].first && newLength <= maxLength) {
                        state[newRow][newCol] = {newEffort, newLength};
                        pq.push({newEffort, newLength, newRow, newCol});
                    }
                }
            }
        }
        
        // If we can't reach the destination within the length constraint
        return -1;
    }
};

// Test cases
int main() {
    cout << "=== PATH WITH MINIMUM EFFORT ===\n\n";
    
    // Test Case 1: Basic example
    cout << "Test Case 1: Basic example\n";
    vector<vector<int>> heights1 = {
        {1, 2, 2},
        {3, 8, 2},
        {5, 3, 5}
    };
    
    cout << "Heights:\n";
    for (const auto& row : heights1) {
        for (int height : row) {
            cout << height << " ";
        }
        cout << endl;
    }
    
    // Find minimum effort path using Dijkstra's algorithm
    int effort1 = PathWithMinimumEffort::minimumEffortPath(heights1);
    cout << "Minimum effort path (Dijkstra): " << effort1 << endl;
    
    // Find minimum effort path using Binary Search + BFS
    int effort1BS = PathWithMinimumEffort::minimumEffortPathBinarySearch(heights1);
    cout << "Minimum effort path (Binary Search + BFS): " << effort1BS << endl;
    
    // Test Case 2: Single cell
    cout << "\nTest Case 2: Single cell\n";
    vector<vector<int>> heights2 = {{1}};
    int effort2 = PathWithMinimumEffort::minimumEffortPath(heights2);
    cout << "Minimum effort path: " << effort2 << endl;
    
    // Test Case 3: Diagonal movement
    cout << "\nTest Case 3: Diagonal movement\n";
    vector<vector<int>> heights3 = {
        {1, 2, 3},
        {3, 8, 4},
        {5, 3, 5}
    };
    
    cout << "Heights:\n";
    for (const auto& row : heights3) {
        for (int height : row) {
            cout << height << " ";
        }
        cout << endl;
    }
    
    // Find minimum effort path with 8 directions
    int effort3 = PathWithMinimumEffort::minimumEffortPath8Directions(heights3);
    cout << "Minimum effort path (8 directions): " << effort3 << endl;
    
    // Test Case 4: Length constraint
    cout << "\nTest Case 4: Length constraint\n";
    vector<vector<int>> heights4 = {
        {1, 2, 3},
        {3, 8, 4},
        {5, 3, 5}
    };
    
    // Find minimum effort path with length constraint
    int maxLength = 4; // Constraint on path length
    int effort4 = PathWithMinimumEffort::minimumEffortPathWithLengthConstraint(heights4, maxLength);
    cout << "Minimum effort path (max length " << maxLength << "): " 
         << (effort4 == -1 ? "Not possible" : to_string(effort4)) << endl;
    
    // Test Case 5: All minimum effort paths
    cout << "\nTest Case 5: All minimum effort paths\n";
    vector<vector<int>> heights5 = {
        {1, 2, 1},
        {1, 2, 1},
        {1, 1, 1}
    };
    
    cout << "Heights:\n";
    for (const auto& row : heights5) {
        for (int height : row) {
            cout << height << " ";
        }
        cout << endl;
    }
    
    // Find all minimum effort paths
    vector<vector<PathWithMinimumEffort::Cell>> allPaths = PathWithMinimumEffort::allMinimumEffortPaths(heights5);
    
    cout << "All minimum effort paths (" << allPaths.size() << " paths):\n";
    for (const auto& path : allPaths) {
        for (size_t i = 0; i < path.size(); i++) {
            cout << "(" << path[i].row << "," << path[i].col << ")";
            if (i < path.size() - 1) cout << " -> ";
        }
        cout << endl;
    }
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. Algorithm Selection:
   - Dijkstra's algorithm: Optimal for single-source shortest path with modified cost function
   - Binary search + BFS: Alternative approach that can be easier to understand
   - Trade-offs between the two approaches in terms of time complexity and implementation

2. Problem Variations:
   - Different definitions of "effort" (e.g., sum of heights, product of heights)
   - Different movement rules (4-directional vs 8-directional)
   - Additional constraints (maximum path length, avoiding certain cells)

3. Optimizations:
   - Early termination when the destination is reached
   - Using a priority queue for efficient selection of next vertex
   - Efficient implementation of binary search to find the minimum valid effort

4. Edge Cases:
   - Single-cell grid
   - Disconnected grid where destination is unreachable
   - Multiple paths with the same minimum effort

5. Real-world Applications:
   - Route planning for terrain navigation
   - Network routing with minimum bandwidth requirement
   - Robot movement planning in varying terrain

COMMON MISTAKES TO AVOID:
1. Using standard Dijkstra's algorithm without modification for maximum edge weight
2. Not handling edge cases properly (e.g., single-cell grid)
3. Inefficient implementation of binary search
4. Not considering all possible directions for movement
5. Forgetting to check for visited cells or outdated entries in the priority queue

RELATED PROBLEMS:
1. Path With Maximum Probability
2. Swim in Rising Water
3. Number of Restricted Paths From First to Last Node
4. Minimum Cost Path
5. The Maze II
*/
