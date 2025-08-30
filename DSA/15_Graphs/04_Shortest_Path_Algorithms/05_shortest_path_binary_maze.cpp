/*
PROBLEM: Shortest Path in Binary Maze
DIFFICULTY: Medium
COMPANIES: Amazon, Google, Microsoft, Facebook
LEETCODE: https://leetcode.com/problems/shortest-path-in-binary-matrix/

PROBLEM STATEMENT:
Given a binary maze (a grid of 0s and 1s), where 0 represents an empty cell (path) and 1 represents a wall.
Find the shortest path from a source cell to a destination cell, traversing only through empty cells (0s).
Movement can be in any of the 4 directions: up, down, left, and right.

Example:
Input: Grid = [
    [0, 0, 0, 0],
    [1, 1, 0, 1],
    [0, 0, 0, 0],
    [1, 0, 1, 0]
]
Source = (0, 0), Destination = (3, 3)
Output: 5 (Path: (0,0) -> (0,1) -> (0,2) -> (1,2) -> (2,2) -> (3,3))

APPROACH & INTUITION:
Since we're looking for the shortest path in an unweighted graph (each step has a cost of 1),
BFS is the optimal algorithm:
1. Treat the maze as a graph where each cell is a vertex and adjacent empty cells are connected
2. Use BFS starting from the source cell
3. Keep track of distances and visited cells
4. If we reach the destination, return the distance
5. If BFS completes without finding a path, return -1 (no path exists)

TIME COMPLEXITY: O(M*N) where M is the number of rows and N is the number of columns in the maze
SPACE COMPLEXITY: O(M*N) for the queue and visited array

SDE II INTERVIEW FOCUS:
- Understanding why BFS is preferred over DFS for shortest path problems
- Efficiently handling grid-based problems (2D arrays as graphs)
- Edge case handling (invalid inputs, no path exists)
- Optimizations for grid traversal

VARIATIONS:
1. 8-direction movement (including diagonals)
2. Different costs for different types of cells
3. Multiple destinations (find shortest path to any of them)
4. Finding all shortest paths
*/

#include <bits/stdc++.h>
using namespace std;

class ShortestPathBinaryMaze {
public:
    // Structure to represent a cell in the maze
    struct Cell {
        int row;
        int col;
        Cell(int r, int c) : row(r), col(c) {}
        
        // Operator for set comparison
        bool operator<(const Cell& other) const {
            if (row != other.row) return row < other.row;
            return col < other.col;
        }
        
        // Equality operator
        bool operator==(const Cell& other) const {
            return row == other.row && col == other.col;
        }
    };
    
    // APPROACH 1: BFS for Shortest Path in Binary Maze - 4 directions
    static int shortestPath(vector<vector<int>>& grid, Cell src, Cell dest) {
        // Check if source or destination is out of bounds or blocked
        if (!isValid(grid, src.row, src.col) || !isValid(grid, dest.row, dest.col) || 
            grid[src.row][src.col] == 1 || grid[dest.row][dest.col] == 1) {
            return -1;
        }
        
        // If source and destination are the same
        if (src == dest) {
            return 0;
        }
        
        int rows = grid.size();
        int cols = grid[0].size();
        
        // Initialize visited array
        vector<vector<bool>> visited(rows, vector<bool>(cols, false));
        visited[src.row][src.col] = true;
        
        // Queue for BFS: {cell, distance}
        queue<pair<Cell, int>> q;
        q.push({src, 0});
        
        // Possible 4-directional moves: up, right, down, left
        vector<pair<int, int>> directions = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};
        
        // BFS
        while (!q.empty()) {
            Cell current = q.front().first;
            int distance = q.front().second;
            q.pop();
            
            // Try all 4 directions
            for (const auto& dir : directions) {
                int newRow = current.row + dir.first;
                int newCol = current.col + dir.second;
                
                // Check if the new cell is valid and not visited
                if (isValid(grid, newRow, newCol) && !visited[newRow][newCol] && grid[newRow][newCol] == 0) {
                    // Mark as visited
                    visited[newRow][newCol] = true;
                    
                    // Create new cell
                    Cell newCell(newRow, newCol);
                    
                    // If this is the destination, return distance + 1
                    if (newCell == dest) {
                        return distance + 1;
                    }
                    
                    // Otherwise, add to queue with increased distance
                    q.push({newCell, distance + 1});
                }
            }
        }
        
        // If we get here, no path was found
        return -1;
    }
    
    // Helper function to check if a cell is valid
    static bool isValid(const vector<vector<int>>& grid, int row, int col) {
        return row >= 0 && row < grid.size() && col >= 0 && col < grid[0].size();
    }
    
    // VARIATION 1: BFS with 8 directions (including diagonals)
    static int shortestPath8Directions(vector<vector<int>>& grid, Cell src, Cell dest) {
        // Check if source or destination is out of bounds or blocked
        if (!isValid(grid, src.row, src.col) || !isValid(grid, dest.row, dest.col) || 
            grid[src.row][src.col] == 1 || grid[dest.row][dest.col] == 1) {
            return -1;
        }
        
        // If source and destination are the same
        if (src == dest) {
            return 0;
        }
        
        int rows = grid.size();
        int cols = grid[0].size();
        
        // Initialize visited array
        vector<vector<bool>> visited(rows, vector<bool>(cols, false));
        visited[src.row][src.col] = true;
        
        // Queue for BFS: {cell, distance}
        queue<pair<Cell, int>> q;
        q.push({src, 0});
        
        // Possible 8-directional moves: up, up-right, right, down-right, down, down-left, left, up-left
        vector<pair<int, int>> directions = {
            {-1, 0}, {-1, 1}, {0, 1}, {1, 1}, {1, 0}, {1, -1}, {0, -1}, {-1, -1}
        };
        
        // BFS
        while (!q.empty()) {
            Cell current = q.front().first;
            int distance = q.front().second;
            q.pop();
            
            // Try all 8 directions
            for (const auto& dir : directions) {
                int newRow = current.row + dir.first;
                int newCol = current.col + dir.second;
                
                // Check if the new cell is valid and not visited
                if (isValid(grid, newRow, newCol) && !visited[newRow][newCol] && grid[newRow][newCol] == 0) {
                    // Mark as visited
                    visited[newRow][newCol] = true;
                    
                    // Create new cell
                    Cell newCell(newRow, newCol);
                    
                    // If this is the destination, return distance + 1
                    if (newCell == dest) {
                        return distance + 1;
                    }
                    
                    // Otherwise, add to queue with increased distance
                    q.push({newCell, distance + 1});
                }
            }
        }
        
        // If we get here, no path was found
        return -1;
    }
    
    // VARIATION 2: BFS with weighted cells (different costs for different types of cells)
    static int shortestPathWeighted(vector<vector<int>>& grid, Cell src, Cell dest) {
        // In this variation, grid values represent costs:
        // 0: Empty cell (cost 1)
        // 1: Wall (impassable)
        // 2-9: Different terrain types with costs equal to their value
        
        // Check if source or destination is out of bounds or blocked
        if (!isValid(grid, src.row, src.col) || !isValid(grid, dest.row, dest.col) || 
            grid[src.row][src.col] == 1 || grid[dest.row][dest.col] == 1) {
            return -1;
        }
        
        // If source and destination are the same
        if (src == dest) {
            return 0;
        }
        
        int rows = grid.size();
        int cols = grid[0].size();
        
        // Initialize distance array
        vector<vector<int>> distance(rows, vector<int>(cols, INT_MAX));
        distance[src.row][src.col] = 0;
        
        // Priority queue for Dijkstra's: {distance, cell}
        priority_queue<pair<int, Cell>, vector<pair<int, Cell>>, greater<pair<int, Cell>>> pq;
        pq.push({0, src});
        
        // Possible 4-directional moves: up, right, down, left
        vector<pair<int, int>> directions = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};
        
        // Dijkstra's algorithm
        while (!pq.empty()) {
            Cell current = pq.top().second;
            int dist = pq.top().first;
            pq.pop();
            
            // If we found the destination
            if (current == dest) {
                return dist;
            }
            
            // If this is an outdated entry
            if (dist > distance[current.row][current.col]) {
                continue;
            }
            
            // Try all 4 directions
            for (const auto& dir : directions) {
                int newRow = current.row + dir.first;
                int newCol = current.col + dir.second;
                
                // Check if the new cell is valid and not a wall
                if (isValid(grid, newRow, newCol) && grid[newRow][newCol] != 1) {
                    // Get the cost of moving to this cell (1 for empty cells, cell value for terrain)
                    int cost = (grid[newRow][newCol] == 0) ? 1 : grid[newRow][newCol];
                    
                    // Calculate new distance
                    int newDist = dist + cost;
                    
                    // If we found a shorter path
                    if (newDist < distance[newRow][newCol]) {
                        distance[newRow][newCol] = newDist;
                        pq.push({newDist, Cell(newRow, newCol)});
                    }
                }
            }
        }
        
        // If we get here, no path was found
        return -1;
    }
    
    // VARIATION 3: Find shortest path to any of multiple destinations
    static int shortestPathMultipleDestinations(vector<vector<int>>& grid, Cell src, vector<Cell>& destinations) {
        // Check if source is out of bounds or blocked
        if (!isValid(grid, src.row, src.col) || grid[src.row][src.col] == 1) {
            return -1;
        }
        
        // Check if source is one of the destinations
        for (const Cell& dest : destinations) {
            if (src == dest) {
                return 0;
            }
        }
        
        int rows = grid.size();
        int cols = grid[0].size();
        
        // Initialize visited array
        vector<vector<bool>> visited(rows, vector<bool>(cols, false));
        visited[src.row][src.col] = true;
        
        // Queue for BFS: {cell, distance}
        queue<pair<Cell, int>> q;
        q.push({src, 0});
        
        // Possible 4-directional moves
        vector<pair<int, int>> directions = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};
        
        // Set of destinations for quick lookup
        set<Cell> destinationSet(destinations.begin(), destinations.end());
        
        // BFS
        while (!q.empty()) {
            Cell current = q.front().first;
            int distance = q.front().second;
            q.pop();
            
            // Try all 4 directions
            for (const auto& dir : directions) {
                int newRow = current.row + dir.first;
                int newCol = current.col + dir.second;
                
                // Check if the new cell is valid and not visited
                if (isValid(grid, newRow, newCol) && !visited[newRow][newCol] && grid[newRow][newCol] == 0) {
                    // Mark as visited
                    visited[newRow][newCol] = true;
                    
                    // Create new cell
                    Cell newCell(newRow, newCol);
                    
                    // If this is one of the destinations, return distance + 1
                    if (destinationSet.find(newCell) != destinationSet.end()) {
                        return distance + 1;
                    }
                    
                    // Otherwise, add to queue with increased distance
                    q.push({newCell, distance + 1});
                }
            }
        }
        
        // If we get here, no path was found to any destination
        return -1;
    }
    
    // VARIATION 4: Find all shortest paths between source and destination
    static vector<vector<Cell>> allShortestPaths(vector<vector<int>>& grid, Cell src, Cell dest) {
        // Check if source or destination is out of bounds or blocked
        if (!isValid(grid, src.row, src.col) || !isValid(grid, dest.row, dest.col) || 
            grid[src.row][src.col] == 1 || grid[dest.row][dest.col] == 1) {
            return {};
        }
        
        // If source and destination are the same
        if (src == dest) {
            return {{src}};
        }
        
        int rows = grid.size();
        int cols = grid[0].size();
        
        // Initialize distance array
        vector<vector<int>> distance(rows, vector<int>(cols, INT_MAX));
        distance[src.row][src.col] = 0;
        
        // Queue for BFS: {cell, distance}
        queue<Cell> q;
        q.push(src);
        
        // Possible 4-directional moves
        vector<pair<int, int>> directions = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};
        
        // BFS to find shortest distance
        bool foundPath = false;
        while (!q.empty() && !foundPath) {
            int size = q.size();
            for (int i = 0; i < size; i++) {
                Cell current = q.front();
                q.pop();
                
                // Try all 4 directions
                for (const auto& dir : directions) {
                    int newRow = current.row + dir.first;
                    int newCol = current.col + dir.second;
                    
                    // Check if the new cell is valid and not visited
                    if (isValid(grid, newRow, newCol) && grid[newRow][newCol] == 0) {
                        Cell newCell(newRow, newCol);
                        
                        // If this is the first time we're seeing this cell
                        if (distance[newRow][newCol] == INT_MAX) {
                            distance[newRow][newCol] = distance[current.row][current.col] + 1;
                            q.push(newCell);
                            
                            // If we found the destination
                            if (newCell == dest) {
                                foundPath = true;
                            }
                        }
                    }
                }
            }
        }
        
        // If no path was found
        if (distance[dest.row][dest.col] == INT_MAX) {
            return {};
        }
        
        // Backtrack to find all shortest paths
        vector<vector<Cell>> result;
        vector<Cell> path;
        path.push_back(dest);
        backtrack(grid, src, dest, distance, path, result, directions);
        
        return result;
    }
    
    // Helper function for backtracking to find all shortest paths
    static void backtrack(const vector<vector<int>>& grid, const Cell& src, const Cell& current, 
                         const vector<vector<int>>& distance, vector<Cell>& path, 
                         vector<vector<Cell>>& result, const vector<pair<int, int>>& directions) {
        // If we reached the source
        if (current == src) {
            // Reverse the path to get source to destination
            vector<Cell> completePath = path;
            reverse(completePath.begin(), completePath.end());
            result.push_back(completePath);
            return;
        }
        
        // Try all 4 directions
        for (const auto& dir : directions) {
            int prevRow = current.row - dir.first;
            int prevCol = current.col - dir.second;
            
            // Check if the previous cell is valid
            if (isValid(grid, prevRow, prevCol) && grid[prevRow][prevCol] == 0) {
                // Check if it's on the shortest path
                if (distance[prevRow][prevCol] == distance[current.row][current.col] - 1) {
                    // Add to path
                    path.push_back(Cell(prevRow, prevCol));
                    // Recurse
                    backtrack(grid, src, Cell(prevRow, prevCol), distance, path, result, directions);
                    // Backtrack
                    path.pop_back();
                }
            }
        }
    }
};

// Utility functions for testing
class MazeUtils {
public:
    // Print a maze
    static void printMaze(const vector<vector<int>>& grid) {
        for (const auto& row : grid) {
            for (int cell : row) {
                cout << cell << " ";
            }
            cout << endl;
        }
    }
    
    // Print a path
    static void printPath(const vector<ShortestPathBinaryMaze::Cell>& path) {
        for (size_t i = 0; i < path.size(); i++) {
            cout << "(" << path[i].row << "," << path[i].col << ")";
            if (i < path.size() - 1) cout << " -> ";
        }
        cout << endl;
    }
    
    // Visualize a path on the maze
    static void visualizePath(const vector<vector<int>>& grid, const vector<ShortestPathBinaryMaze::Cell>& path) {
        vector<vector<char>> visual(grid.size(), vector<char>(grid[0].size(), ' '));
        
        // Fill in walls
        for (int i = 0; i < grid.size(); i++) {
            for (int j = 0; j < grid[0].size(); j++) {
                if (grid[i][j] == 1) {
                    visual[i][j] = '#'; // Wall
                } else {
                    visual[i][j] = '.'; // Empty cell
                }
            }
        }
        
        // Mark path
        for (size_t i = 0; i < path.size(); i++) {
            int row = path[i].row;
            int col = path[i].col;
            
            if (i == 0) {
                visual[row][col] = 'S'; // Source
            } else if (i == path.size() - 1) {
                visual[row][col] = 'D'; // Destination
            } else {
                visual[row][col] = '*'; // Path
            }
        }
        
        // Print visualization
        for (const auto& row : visual) {
            for (char cell : row) {
                cout << cell << " ";
            }
            cout << endl;
        }
    }
};

// Test cases
int main() {
    cout << "=== SHORTEST PATH IN BINARY MAZE ===\n\n";
    
    // Test Case 1: Basic example
    cout << "Test Case 1: Basic example\n";
    vector<vector<int>> grid1 = {
        {0, 0, 0, 0},
        {1, 1, 0, 1},
        {0, 0, 0, 0},
        {1, 0, 1, 0}
    };
    ShortestPathBinaryMaze::Cell src1(0, 0);
    ShortestPathBinaryMaze::Cell dest1(3, 3);
    
    cout << "Maze:\n";
    MazeUtils::printMaze(grid1);
    cout << "Source: (" << src1.row << "," << src1.col << ")\n";
    cout << "Destination: (" << dest1.row << "," << dest1.col << ")\n";
    
    // Find shortest path using 4 directions
    int distance1 = ShortestPathBinaryMaze::shortestPath(grid1, src1, dest1);
    cout << "Shortest path distance (4 directions): " << distance1 << endl;
    
    // Find all shortest paths
    vector<vector<ShortestPathBinaryMaze::Cell>> allPaths1 = 
        ShortestPathBinaryMaze::allShortestPaths(grid1, src1, dest1);
    
    cout << "All shortest paths (" << allPaths1.size() << " paths):\n";
    for (const auto& path : allPaths1) {
        MazeUtils::printPath(path);
    }
    
    // Visualize one of the paths
    if (!allPaths1.empty()) {
        cout << "Visualization of one path:\n";
        MazeUtils::visualizePath(grid1, allPaths1[0]);
    }
    
    // Test Case 2: No path exists
    cout << "\nTest Case 2: No path exists\n";
    vector<vector<int>> grid2 = {
        {0, 0, 0, 0},
        {1, 1, 1, 1},
        {0, 0, 0, 0},
        {0, 0, 0, 0}
    };
    ShortestPathBinaryMaze::Cell src2(0, 0);
    ShortestPathBinaryMaze::Cell dest2(3, 3);
    
    cout << "Maze:\n";
    MazeUtils::printMaze(grid2);
    cout << "Source: (" << src2.row << "," << src2.col << ")\n";
    cout << "Destination: (" << dest2.row << "," << dest2.col << ")\n";
    
    // Find shortest path
    int distance2 = ShortestPathBinaryMaze::shortestPath(grid2, src2, dest2);
    cout << "Shortest path distance: " << (distance2 == -1 ? "No path exists" : to_string(distance2)) << endl;
    
    // Test Case 3: 8-directional movement
    cout << "\nTest Case 3: 8-directional movement\n";
    vector<vector<int>> grid3 = {
        {0, 0, 0, 0},
        {1, 1, 0, 1},
        {0, 0, 0, 0},
        {1, 0, 1, 0}
    };
    ShortestPathBinaryMaze::Cell src3(0, 0);
    ShortestPathBinaryMaze::Cell dest3(3, 3);
    
    cout << "Maze:\n";
    MazeUtils::printMaze(grid3);
    cout << "Source: (" << src3.row << "," << src3.col << ")\n";
    cout << "Destination: (" << dest3.row << "," << dest3.col << ")\n";
    
    // Find shortest path using 8 directions
    int distance3 = ShortestPathBinaryMaze::shortestPath8Directions(grid3, src3, dest3);
    cout << "Shortest path distance (8 directions): " << distance3 << endl;
    
    // Test Case 4: Weighted cells
    cout << "\nTest Case 4: Weighted cells\n";
    vector<vector<int>> grid4 = {
        {0, 2, 0, 0},
        {1, 1, 0, 1},
        {0, 3, 2, 0},
        {1, 0, 1, 0}
    };
    ShortestPathBinaryMaze::Cell src4(0, 0);
    ShortestPathBinaryMaze::Cell dest4(3, 3);
    
    cout << "Maze (0: cost 1, 1: wall, 2-9: cost equals value):\n";
    MazeUtils::printMaze(grid4);
    cout << "Source: (" << src4.row << "," << src4.col << ")\n";
    cout << "Destination: (" << dest4.row << "," << dest4.col << ")\n";
    
    // Find shortest path with weighted cells
    int distance4 = ShortestPathBinaryMaze::shortestPathWeighted(grid4, src4, dest4);
    cout << "Shortest path distance (weighted): " << distance4 << endl;
    
    // Test Case 5: Multiple destinations
    cout << "\nTest Case 5: Multiple destinations\n";
    vector<vector<int>> grid5 = {
        {0, 0, 0, 0},
        {1, 1, 0, 1},
        {0, 0, 0, 0},
        {1, 0, 1, 0}
    };
    ShortestPathBinaryMaze::Cell src5(0, 0);
    vector<ShortestPathBinaryMaze::Cell> destinations5 = {
        ShortestPathBinaryMaze::Cell(3, 3),
        ShortestPathBinaryMaze::Cell(2, 0),
        ShortestPathBinaryMaze::Cell(0, 3)
    };
    
    cout << "Maze:\n";
    MazeUtils::printMaze(grid5);
    cout << "Source: (" << src5.row << "," << src5.col << ")\n";
    cout << "Destinations: ";
    for (const auto& dest : destinations5) {
        cout << "(" << dest.row << "," << dest.col << ") ";
    }
    cout << endl;
    
    // Find shortest path to any destination
    int distance5 = ShortestPathBinaryMaze::shortestPathMultipleDestinations(grid5, src5, destinations5);
    cout << "Shortest path to any destination: " << distance5 << endl;
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. BFS vs. DFS for Shortest Path:
   - BFS guarantees the shortest path in unweighted graphs
   - DFS might not find the shortest path, better suited for exploring all paths
   - For weighted graphs, use Dijkstra's algorithm or A* search

2. Grid Representation as Graph:
   - Each cell is a vertex in the graph
   - Adjacent cells form edges
   - For 4-direction movement, each vertex has at most 4 neighbors
   - For 8-direction movement, each vertex has at most 8 neighbors

3. Optimizations:
   - Early termination: Stop BFS when destination is reached
   - Bidirectional search: Start from both source and destination
   - A* search: Use heuristic (e.g., Manhattan distance) to guide the search
   - Avoid revisiting cells by using a visited array

4. Edge Cases:
   - Source or destination out of bounds
   - Source or destination is a wall
   - No path exists between source and destination
   - Multiple valid shortest paths

5. Real-world Applications:
   - Robot navigation in grid-based environments
   - Game pathfinding (e.g., Pacman)
   - Routing in circuit design
   - Maze solving algorithms

COMMON MISTAKES TO AVOID:
1. Not checking bounds before accessing grid cells
2. Forgetting to mark cells as visited, leading to infinite loops
3. Using DFS instead of BFS for shortest path
4. Not handling edge cases (source/destination invalid, no path exists)
5. Inefficient implementations that check the same cells multiple times

RELATED PROBLEMS:
1. Number of Islands
2. Walls and Gates
3. 0/1 Matrix
4. Word Search
5. Knight's Tour
*/
