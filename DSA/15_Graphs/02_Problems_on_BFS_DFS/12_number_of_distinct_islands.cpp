/*
PROBLEM: Number of Distinct Islands
DIFFICULTY: Hard
COMPANIES: Amazon, Google, Microsoft, ByteDance
LEETCODE: https://leetcode.com/problems/number-of-distinct-islands/

PROBLEM STATEMENT:
You are given an m x n binary matrix grid. An island is a group of 1's (representing land) connected 
4-directionally (horizontal or vertical). You may assume all four edges of the grid are surrounded by water.

An island is considered to be the same as another if and only if one island can be translated (and not 
rotated or reflected) to equal the other.

Return the number of distinct islands.

Example 1:
Input: grid = [
  [1,1,0,0,0],
  [1,1,0,0,0],
  [0,0,0,1,1],
  [0,0,0,1,1]
]
Output: 1
Explanation: The two islands are identical in shape. So count = 1.

Example 2:
Input: grid = [
  [1,1,0,1,1],
  [1,0,0,0,0],
  [0,0,0,0,1],
  [1,1,0,1,1]
]
Output: 3
Explanation: The three islands have distinct shapes.

APPROACH & INTUITION:
We need to identify all islands and then determine which ones have the same shape. To do this:
1. Use DFS/BFS to find all islands in the grid
2. For each island, capture its shape in a way that is invariant to translation
3. Count the number of unique shapes

One approach is to represent each island as a set of coordinates relative to the island's top-left corner.
Another approach is to encode the DFS/BFS path as a string, which uniquely identifies the shape.

TIME COMPLEXITY: O(m * n) where m and n are the dimensions of the grid
SPACE COMPLEXITY: O(m * n) for storing island shapes

SDE II INTERVIEW FOCUS:
- Shape representation that is invariant to translation
- Efficient encoding of island shapes
- Comparison of different shape encoding strategies
- Handling edge cases

VARIATIONS:
1. Count islands with specific shapes (e.g., L-shaped islands)
2. Find the largest island of each distinct shape
3. Consider rotations and reflections as the same shape
*/

#include <bits/stdc++.h>
using namespace std;

class NumberOfDistinctIslands {
public:
    // APPROACH 1: DFS with path signature encoding
    static int numDistinctIslands(vector<vector<int>>& grid) {
        if (grid.empty() || grid[0].empty()) return 0;
        
        int m = grid.size();
        int n = grid[0].size();
        
        // Set to store unique island shapes
        unordered_set<string> distinctIslands;
        
        // Visit each cell in the grid
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1) {
                    // Perform DFS and get island signature
                    string signature;
                    dfsWithSignature(grid, i, j, i, j, signature, 'o'); // 'o' for origin
                    
                    // Add the signature to the set if it's not empty
                    if (!signature.empty()) {
                        distinctIslands.insert(signature);
                    }
                }
            }
        }
        
        // Return the number of distinct islands
        return distinctIslands.size();
    }
    
private:
    // DFS with path signature
    static void dfsWithSignature(vector<vector<int>>& grid, int i, int j, 
                                int baseI, int baseJ, string& signature, char dir) {
        int m = grid.size();
        int n = grid[0].size();
        
        // Check boundaries and if cell is land
        if (i < 0 || i >= m || j < 0 || j >= n || grid[i][j] != 1) {
            return;
        }
        
        // Mark as visited
        grid[i][j] = 2;
        
        // Add direction to signature
        signature += dir;
        
        // Explore in all four directions with distinct directions
        dfsWithSignature(grid, i+1, j, baseI, baseJ, signature, 'd'); // down
        dfsWithSignature(grid, i-1, j, baseI, baseJ, signature, 'u'); // up
        dfsWithSignature(grid, i, j+1, baseI, baseJ, signature, 'r'); // right
        dfsWithSignature(grid, i, j-1, baseI, baseJ, signature, 'l'); // left
        
        // Add a delimiter to mark the end of this path
        signature += 'b'; // back
    }
    
public:
    // APPROACH 2: BFS with coordinate set encoding
    static int numDistinctIslandsBFS(vector<vector<int>>& grid) {
        if (grid.empty() || grid[0].empty()) return 0;
        
        int m = grid.size();
        int n = grid[0].size();
        
        // Set to store unique island shapes (as strings)
        set<string> distinctIslands;
        
        // Visit each cell in the grid
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1) {
                    // Collect island coordinates
                    vector<pair<int, int>> island;
                    bfsCollectIsland(grid, i, j, island);
                    
                    // Normalize island coordinates
                    string signature = normalizeIsland(island);
                    
                    // Add to set if not empty
                    if (!signature.empty()) {
                        distinctIslands.insert(signature);
                    }
                }
            }
        }
        
        // Return the number of distinct islands
        return distinctIslands.size();
    }
    
private:
    // BFS to collect island coordinates
    static void bfsCollectIsland(vector<vector<int>>& grid, int startI, int startJ, 
                                vector<pair<int, int>>& island) {
        int m = grid.size();
        int n = grid[0].size();
        
        queue<pair<int, int>> q;
        q.push({startI, startJ});
        grid[startI][startJ] = 2; // Mark as visited
        
        // Direction arrays
        int dx[] = {-1, 1, 0, 0};
        int dy[] = {0, 0, -1, 1};
        
        while (!q.empty()) {
            auto [i, j] = q.front();
            q.pop();
            
            // Add to island
            island.push_back({i - startI, j - startJ}); // Relative coordinates
            
            // Check all four directions
            for (int k = 0; k < 4; k++) {
                int ni = i + dx[k];
                int nj = j + dy[k];
                
                if (ni >= 0 && ni < m && nj >= 0 && nj < n && grid[ni][nj] == 1) {
                    grid[ni][nj] = 2; // Mark as visited
                    q.push({ni, nj});
                }
            }
        }
    }
    
    // Normalize island coordinates to create a signature
    static string normalizeIsland(vector<pair<int, int>>& island) {
        // Sort by row, then by column
        sort(island.begin(), island.end());
        
        // Create a string signature
        string signature;
        for (const auto& [i, j] : island) {
            signature += to_string(i) + "," + to_string(j) + "|";
        }
        
        return signature;
    }
    
public:
    // APPROACH 3: Hashable shape encoding with complex numbers
    static int numDistinctIslandsComplex(vector<vector<int>>& grid) {
        if (grid.empty() || grid[0].empty()) return 0;
        
        int m = grid.size();
        int n = grid[0].size();
        
        // Set to store unique island shapes (using complex number representation)
        set<vector<pair<int, int>>> distinctIslands;
        
        // Visit each cell in the grid
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1) {
                    // Collect island coordinates
                    vector<pair<int, int>> island;
                    dfsCollectIsland(grid, i, j, i, j, island);
                    
                    // Add to set if not empty
                    if (!island.empty()) {
                        distinctIslands.insert(island);
                    }
                }
            }
        }
        
        // Return the number of distinct islands
        return distinctIslands.size();
    }
    
private:
    // DFS to collect normalized island coordinates
    static void dfsCollectIsland(vector<vector<int>>& grid, int i, int j, 
                                int baseI, int baseJ, vector<pair<int, int>>& island) {
        int m = grid.size();
        int n = grid[0].size();
        
        // Check boundaries and if cell is land
        if (i < 0 || i >= m || j < 0 || j >= n || grid[i][j] != 1) {
            return;
        }
        
        // Mark as visited
        grid[i][j] = 2;
        
        // Add relative coordinates to island
        island.push_back({i - baseI, j - baseJ});
        
        // Explore in all four directions
        dfsCollectIsland(grid, i+1, j, baseI, baseJ, island);
        dfsCollectIsland(grid, i-1, j, baseI, baseJ, island);
        dfsCollectIsland(grid, i, j+1, baseI, baseJ, island);
        dfsCollectIsland(grid, i, j-1, baseI, baseJ, island);
    }
    
public:
    // VARIATION 1: Count islands with specific shapes (e.g., L-shaped)
    static int countLShapedIslands(vector<vector<int>>& grid) {
        if (grid.empty() || grid[0].empty()) return 0;
        
        int m = grid.size();
        int n = grid[0].size();
        int count = 0;
        
        // Visit each cell in the grid
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1) {
                    // Collect island coordinates
                    vector<pair<int, int>> island;
                    dfsCollectIsland(grid, i, j, i, j, island);
                    
                    // Check if island is L-shaped
                    if (isLShaped(island)) {
                        count++;
                    }
                }
            }
        }
        
        return count;
    }
    
private:
    // Check if an island is L-shaped
    static bool isLShaped(const vector<pair<int, int>>& island) {
        // An L-shape needs at least 3 cells
        if (island.size() < 3) return false;
        
        // Find the bounding box
        int minX = INT_MAX, maxX = INT_MIN;
        int minY = INT_MAX, maxY = INT_MIN;
        
        for (const auto& [x, y] : island) {
            minX = min(minX, x);
            maxX = max(maxX, x);
            minY = min(minY, y);
            maxY = max(maxY, y);
        }
        
        int width = maxX - minX + 1;
        int height = maxY - minY + 1;
        
        // Simple check for L-shape: width + height - 1 should equal the number of cells
        // and width >= 2 and height >= 2
        if (width >= 2 && height >= 2 && island.size() == width + height - 1) {
            // Create a grid representing the island
            vector<vector<bool>> shape(width, vector<bool>(height, false));
            
            for (const auto& [x, y] : island) {
                shape[x - minX][y - minY] = true;
            }
            
            // Count corners (cells with exactly 2 neighbors)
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
    
public:
    // VARIATION 2: Find the largest island of each distinct shape
    static vector<int> largestDistinctIslands(vector<vector<int>>& grid) {
        if (grid.empty() || grid[0].empty()) return {};
        
        int m = grid.size();
        int n = grid[0].size();
        
        // Map to store the largest island of each shape
        unordered_map<string, int> largestIslands;
        
        // Visit each cell in the grid
        vector<vector<int>> gridCopy = grid; // Make a copy to preserve original
        
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (gridCopy[i][j] == 1) {
                    // Collect island coordinates
                    vector<pair<int, int>> island;
                    dfsCollectIsland(gridCopy, i, j, i, j, island);
                    
                    // Create a signature for the island
                    string signature = normalizeIsland(island);
                    
                    // Update largest island of this shape
                    largestIslands[signature] = max(largestIslands[signature], (int)island.size());
                }
            }
        }
        
        // Collect sizes of largest islands
        vector<int> result;
        for (const auto& [signature, size] : largestIslands) {
            result.push_back(size);
        }
        
        // Sort in descending order
        sort(result.begin(), result.end(), greater<int>());
        
        return result;
    }
    
    // VARIATION 3: Consider rotations and reflections as the same shape
    static int numDistinctIslandsWithRotations(vector<vector<int>>& grid) {
        if (grid.empty() || grid[0].empty()) return 0;
        
        int m = grid.size();
        int n = grid[0].size();
        
        // Set to store unique island shapes (considering rotations and reflections)
        set<vector<string>> distinctIslands;
        
        // Visit each cell in the grid
        vector<vector<int>> gridCopy = grid; // Make a copy to preserve original
        
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (gridCopy[i][j] == 1) {
                    // Collect island coordinates
                    vector<pair<int, int>> island;
                    dfsCollectIsland(gridCopy, i, j, i, j, island);
                    
                    // Generate all rotations and reflections
                    vector<string> canonicalForms = getAllCanonicalForms(island);
                    
                    // Add to set if not empty
                    if (!canonicalForms.empty()) {
                        distinctIslands.insert(canonicalForms);
                    }
                }
            }
        }
        
        // Return the number of distinct islands
        return distinctIslands.size();
    }
    
private:
    // Generate all rotations and reflections of an island
    static vector<string> getAllCanonicalForms(const vector<pair<int, int>>& island) {
        // 8 possible transformations: 4 rotations x 2 reflections
        vector<vector<pair<int, int>>> transformations(8);
        
        for (const auto& [x, y] : island) {
            // Original
            transformations[0].push_back({x, y});
            // Rotate 90°
            transformations[1].push_back({-y, x});
            // Rotate 180°
            transformations[2].push_back({-x, -y});
            // Rotate 270°
            transformations[3].push_back({y, -x});
            // Reflect horizontally
            transformations[4].push_back({x, -y});
            // Reflect vertically
            transformations[5].push_back({-x, y});
            // Reflect diagonally (/)
            transformations[6].push_back({y, x});
            // Reflect diagonally (\)
            transformations[7].push_back({-y, -x});
        }
        
        // Normalize each transformation
        vector<string> canonicalForms;
        for (auto& transformation : transformations) {
            // Normalize
            int minX = INT_MAX, minY = INT_MAX;
            for (const auto& [x, y] : transformation) {
                minX = min(minX, x);
                minY = min(minY, y);
            }
            
            // Shift to origin
            for (auto& [x, y] : transformation) {
                x -= minX;
                y -= minY;
            }
            
            // Sort
            sort(transformation.begin(), transformation.end());
            
            // Create signature
            string signature;
            for (const auto& [x, y] : transformation) {
                signature += to_string(x) + "," + to_string(y) + "|";
            }
            
            canonicalForms.push_back(signature);
        }
        
        // Sort to get the canonical form
        sort(canonicalForms.begin(), canonicalForms.end());
        
        return canonicalForms;
    }
};

// Utility functions for testing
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
    
    static vector<vector<int>> createCopy(vector<vector<int>>& grid) {
        return vector<vector<int>>(grid);
    }
};

// Test cases
int main() {
    cout << "=== NUMBER OF DISTINCT ISLANDS ===\n\n";
    
    // Test Case 1: One distinct island (two identical islands)
    cout << "Test Case 1: One Distinct Island\n";
    vector<vector<int>> grid1 = {
        {1, 1, 0, 0, 0},
        {1, 1, 0, 0, 0},
        {0, 0, 0, 1, 1},
        {0, 0, 0, 1, 1}
    };
    
    cout << "Grid:\n";
    TestUtils::printGrid(grid1);
    
    vector<vector<int>> grid1Copy1 = TestUtils::createCopy(grid1);
    vector<vector<int>> grid1Copy2 = TestUtils::createCopy(grid1);
    vector<vector<int>> grid1Copy3 = TestUtils::createCopy(grid1);
    
    cout << "\nNumber of Distinct Islands (DFS Path): " 
         << NumberOfDistinctIslands::numDistinctIslands(grid1Copy1) << "\n";
    
    cout << "Number of Distinct Islands (BFS Coords): " 
         << NumberOfDistinctIslands::numDistinctIslandsBFS(grid1Copy2) << "\n";
    
    cout << "Number of Distinct Islands (Complex): " 
         << NumberOfDistinctIslands::numDistinctIslandsComplex(grid1Copy3) << "\n";
    
    // Test Case 2: Three distinct islands
    cout << "\nTest Case 2: Three Distinct Islands\n";
    vector<vector<int>> grid2 = {
        {1, 1, 0, 1, 1},
        {1, 0, 0, 0, 0},
        {0, 0, 0, 0, 1},
        {1, 1, 0, 1, 1}
    };
    
    cout << "Grid:\n";
    TestUtils::printGrid(grid2);
    
    vector<vector<int>> grid2Copy = TestUtils::createCopy(grid2);
    
    cout << "\nNumber of Distinct Islands: " 
         << NumberOfDistinctIslands::numDistinctIslands(grid2Copy) << "\n";
    
    // Test Case 3: L-shaped islands
    cout << "\nTest Case 3: L-shaped Islands\n";
    vector<vector<int>> grid3 = {
        {1, 1, 0, 0, 0},
        {1, 0, 0, 0, 0},
        {0, 0, 0, 1, 1},
        {0, 0, 0, 1, 0}
    };
    
    cout << "Grid:\n";
    TestUtils::printGrid(grid3);
    
    vector<vector<int>> grid3Copy1 = TestUtils::createCopy(grid3);
    vector<vector<int>> grid3Copy2 = TestUtils::createCopy(grid3);
    
    cout << "\nNumber of Distinct Islands: " 
         << NumberOfDistinctIslands::numDistinctIslands(grid3Copy1) << "\n";
    
    cout << "Number of L-shaped Islands: " 
         << NumberOfDistinctIslands::countLShapedIslands(grid3Copy2) << "\n";
    
    // Test Case 4: Largest islands of each shape
    cout << "\nTest Case 4: Largest Islands of Each Shape\n";
    vector<vector<int>> grid4 = {
        {1, 1, 0, 1, 1},
        {1, 0, 0, 1, 0},
        {0, 0, 0, 0, 1},
        {1, 1, 0, 1, 1}
    };
    
    cout << "Grid:\n";
    TestUtils::printGrid(grid4);
    
    vector<vector<int>> grid4Copy = TestUtils::createCopy(grid4);
    
    cout << "\nLargest Islands of Each Shape: ";
    vector<int> largestIslands = NumberOfDistinctIslands::largestDistinctIslands(grid4Copy);
    for (int size : largestIslands) {
        cout << size << " ";
    }
    cout << "\n";
    
    // Test Case 5: With rotations and reflections
    cout << "\nTest Case 5: With Rotations and Reflections\n";
    vector<vector<int>> grid5 = {
        {1, 1, 0, 0, 0},
        {1, 0, 0, 0, 0},
        {0, 0, 0, 0, 1},
        {0, 0, 0, 1, 1}
    };
    
    cout << "Grid:\n";
    TestUtils::printGrid(grid5);
    
    vector<vector<int>> grid5Copy1 = TestUtils::createCopy(grid5);
    vector<vector<int>> grid5Copy2 = TestUtils::createCopy(grid5);
    
    cout << "\nNumber of Distinct Islands (Without Rotations): " 
         << NumberOfDistinctIslands::numDistinctIslands(grid5Copy1) << "\n";
    
    cout << "Number of Distinct Islands (With Rotations): " 
         << NumberOfDistinctIslands::numDistinctIslandsWithRotations(grid5Copy2) << "\n";
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. Shape Representation:
   - Using path signatures (DFS/BFS traversal order)
   - Using normalized coordinates relative to a reference point
   - Handling rotations and reflections

2. Time and Space Complexity:
   - Time: O(m*n) for all approaches
   - Space: O(m*n) for storing island shapes
   - Additional considerations for rotation/reflection handling

3. Efficient Set Representation:
   - String encoding vs. custom hash functions
   - Canonicalization of shapes for rotation/reflection invariance

4. Edge Cases to Consider:
   - Empty grid
   - Single cell islands
   - Islands with complex shapes
   - Multiple islands with the same shape

COMMON MISTAKES TO AVOID:
1. Not normalizing island coordinates properly
2. Using a representation that is not invariant to translation
3. Confusing rotation/reflection invariance with translation invariance
4. Incorrect DFS/BFS traversal that doesn't capture the shape completely
5. Not handling edge cases properly

RELATED PROBLEMS:
1. Number of Islands
2. Island Perimeter
3. Max Area of Island
4. Surrounded Regions
5. Number of Enclaves

REAL-WORLD APPLICATIONS:
1. Geographic Information Systems: Analyzing land formations
2. Image Processing: Pattern recognition in binary images
3. Computer Vision: Object identification by shape
4. Game Development: Procedural map generation
5. Circuit Design: Identifying unique component layouts
*/
