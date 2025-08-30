/*
PROBLEM: Surrounded Regions
DIFFICULTY: Hard
COMPANIES: Google, Amazon, Microsoft, Facebook, Bloomberg
LEETCODE: https://leetcode.com/problems/surrounded-regions/

PROBLEM STATEMENT:
Given an m x n matrix board containing 'X' and 'O', capture all regions that are 4-directionally 
surrounded by 'X'.

A region is captured by flipping all 'O's into 'X's in that surrounded region.

Example 1:
Input: board = [
  ["X","X","X","X"],
  ["X","O","O","X"],
  ["X","X","O","X"],
  ["X","O","X","X"]
]
Output: [
  ["X","X","X","X"],
  ["X","X","X","X"],
  ["X","X","X","X"],
  ["X","O","X","X"]
]
Explanation: The 'O' at position (3,1) is not captured because it's on the border.

Example 2:
Input: board = [["X"]]
Output: [["X"]]

APPROACH & INTUITION:
The key insight is that any 'O' that is connected to a border 'O' cannot be captured.
1. Find all 'O's on the border of the board
2. Use DFS to mark all 'O's connected to border 'O's (mark them as 'E' for "escape")
3. Capture all remaining 'O's by changing them to 'X'
4. Change all 'E's back to 'O's

TIME COMPLEXITY: O(m × n) where m and n are the dimensions of the board
SPACE COMPLEXITY: O(m × n) for the recursive call stack in worst case

SDE II INTERVIEW FOCUS:
- DFS implementation and boundary handling
- Avoiding visited array by modifying the board
- Approach: marking border-connected regions vs. finding surrounded regions
- Edge cases handling

VARIATIONS:
1. Find the size of each captured region
2. Count the number of captured regions
3. Find the perimeter of each region
*/

#include <bits/stdc++.h>
using namespace std;

class SurroundedRegions {
public:
    // APPROACH 1: DFS - Mark border-connected regions
    static void solve(vector<vector<char>>& board) {
        if (board.empty() || board[0].empty()) return;
        
        int m = board.size();
        int n = board[0].size();
        
        // Step 1: Mark all border-connected 'O's as 'E' (escape)
        
        // Check first and last row
        for (int j = 0; j < n; j++) {
            if (board[0][j] == 'O') {
                dfs(board, 0, j);
            }
            if (board[m-1][j] == 'O') {
                dfs(board, m-1, j);
            }
        }
        
        // Check first and last column
        for (int i = 0; i < m; i++) {
            if (board[i][0] == 'O') {
                dfs(board, i, 0);
            }
            if (board[i][n-1] == 'O') {
                dfs(board, i, n-1);
            }
        }
        
        // Step 2: Capture all unmarked 'O's and restore 'E's to 'O's
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (board[i][j] == 'O') {
                    board[i][j] = 'X'; // Capture
                } else if (board[i][j] == 'E') {
                    board[i][j] = 'O'; // Restore
                }
            }
        }
    }
    
private:
    // DFS to mark connected 'O's as 'E'
    static void dfs(vector<vector<char>>& board, int i, int j) {
        int m = board.size();
        int n = board[0].size();
        
        // Check boundaries and if cell is 'O'
        if (i < 0 || i >= m || j < 0 || j >= n || board[i][j] != 'O') {
            return;
        }
        
        // Mark as escaped
        board[i][j] = 'E';
        
        // Visit all 4 directions
        dfs(board, i+1, j);
        dfs(board, i-1, j);
        dfs(board, i, j+1);
        dfs(board, i, j-1);
    }
    
public:
    // APPROACH 2: BFS - Mark border-connected regions
    static void solveBFS(vector<vector<char>>& board) {
        if (board.empty() || board[0].empty()) return;
        
        int m = board.size();
        int n = board[0].size();
        queue<pair<int, int>> q;
        
        // Add all border 'O's to queue
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if ((i == 0 || i == m-1 || j == 0 || j == n-1) && board[i][j] == 'O') {
                    q.push({i, j});
                    board[i][j] = 'E'; // Mark as escaped
                }
            }
        }
        
        // BFS to mark all connected 'O's
        int dx[] = {-1, 1, 0, 0};
        int dy[] = {0, 0, -1, 1};
        
        while (!q.empty()) {
            auto [x, y] = q.front();
            q.pop();
            
            for (int k = 0; k < 4; k++) {
                int nx = x + dx[k];
                int ny = y + dy[k];
                
                if (nx >= 0 && nx < m && ny >= 0 && ny < n && board[nx][ny] == 'O') {
                    board[nx][ny] = 'E';
                    q.push({nx, ny});
                }
            }
        }
        
        // Capture unmarked 'O's and restore 'E's
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (board[i][j] == 'O') {
                    board[i][j] = 'X';
                } else if (board[i][j] == 'E') {
                    board[i][j] = 'O';
                }
            }
        }
    }
    
    // APPROACH 3: Union-Find - Group connected regions
    static void solveUnionFind(vector<vector<char>>& board) {
        if (board.empty() || board[0].empty()) return;
        
        int m = board.size();
        int n = board[0].size();
        
        // Create disjoint set with an extra node for border
        // Cells are represented as i*n + j, and border is m*n
        int borderNode = m * n;
        UnionFind uf(m * n + 1);
        
        // Connect all border 'O's to the borderNode
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (board[i][j] == 'O') {
                    // If cell is on border, connect to borderNode
                    if (i == 0 || i == m-1 || j == 0 || j == n-1) {
                        uf.unite(i * n + j, borderNode);
                    }
                    // Connect with adjacent 'O's
                    if (i > 0 && board[i-1][j] == 'O') {
                        uf.unite(i * n + j, (i-1) * n + j);
                    }
                    if (j > 0 && board[i][j-1] == 'O') {
                        uf.unite(i * n + j, i * n + j - 1);
                    }
                }
            }
        }
        
        // Capture all 'O's not connected to borderNode
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (board[i][j] == 'O' && !uf.isConnected(i * n + j, borderNode)) {
                    board[i][j] = 'X';
                }
            }
        }
    }
    
private:
    // Union-Find data structure
    class UnionFind {
    private:
        vector<int> parent;
        vector<int> rank;
        
    public:
        UnionFind(int n) : parent(n), rank(n, 0) {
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
        
        bool isConnected(int x, int y) {
            return find(x) == find(y);
        }
    };
    
public:
    // VARIATION 1: Count and size of captured regions
    static pair<int, vector<int>> countAndSizeCapturedRegions(vector<vector<char>>& board) {
        if (board.empty() || board[0].empty()) return {0, {}};
        
        int m = board.size();
        int n = board[0].size();
        vector<vector<char>> boardCopy = board;
        
        // Step 1: Mark all border-connected 'O's as 'E'
        for (int j = 0; j < n; j++) {
            if (boardCopy[0][j] == 'O') dfs(boardCopy, 0, j);
            if (boardCopy[m-1][j] == 'O') dfs(boardCopy, m-1, j);
        }
        
        for (int i = 0; i < m; i++) {
            if (boardCopy[i][0] == 'O') dfs(boardCopy, i, 0);
            if (boardCopy[i][n-1] == 'O') dfs(boardCopy, i, n-1);
        }
        
        // Step 2: Count and measure size of captured regions
        int count = 0;
        vector<int> sizes;
        
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (boardCopy[i][j] == 'O') {
                    count++;
                    int size = measureRegionSize(boardCopy, i, j);
                    sizes.push_back(size);
                }
            }
        }
        
        // Restore the board (for testing purposes)
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (boardCopy[i][j] == 'E') {
                    boardCopy[i][j] = 'O';
                }
            }
        }
        
        return {count, sizes};
    }
    
private:
    // Measure size of a region and mark it as 'X'
    static int measureRegionSize(vector<vector<char>>& board, int i, int j) {
        int m = board.size();
        int n = board[0].size();
        
        if (i < 0 || i >= m || j < 0 || j >= n || board[i][j] != 'O') {
            return 0;
        }
        
        board[i][j] = 'X'; // Mark as visited
        
        int size = 1 + 
            measureRegionSize(board, i+1, j) +
            measureRegionSize(board, i-1, j) +
            measureRegionSize(board, i, j+1) +
            measureRegionSize(board, i, j-1);
            
        return size;
    }
};

// Utility function for testing
class TestUtils {
public:
    static void printBoard(vector<vector<char>>& board) {
        for (auto& row : board) {
            for (char c : row) {
                cout << c << " ";
            }
            cout << "\n";
        }
    }
};

// Test cases
int main() {
    cout << "=== SURROUNDED REGIONS ===\n\n";
    
    // Test Case 1: Standard example
    cout << "Test Case 1: Standard Example\n";
    vector<vector<char>> board1 = {
        {'X', 'X', 'X', 'X'},
        {'X', 'O', 'O', 'X'},
        {'X', 'X', 'O', 'X'},
        {'X', 'O', 'X', 'X'}
    };
    
    cout << "Original Board:\n";
    TestUtils::printBoard(board1);
    
    // Make a copy for each approach
    vector<vector<char>> board1Copy1 = board1;
    vector<vector<char>> board1Copy2 = board1;
    
    cout << "\nAfter DFS:\n";
    SurroundedRegions::solve(board1Copy1);
    TestUtils::printBoard(board1Copy1);
    
    cout << "\nAfter BFS:\n";
    SurroundedRegions::solveBFS(board1Copy2);
    TestUtils::printBoard(board1Copy2);
    
    // Test Case 2: No captured regions (all connected to border)
    cout << "\nTest Case 2: No Captured Regions\n";
    vector<vector<char>> board2 = {
        {'X', 'X', 'X', 'X'},
        {'X', 'O', 'O', 'X'},
        {'X', 'O', 'O', 'X'},
        {'X', 'O', 'X', 'X'}
    };
    
    cout << "Original Board:\n";
    TestUtils::printBoard(board2);
    
    SurroundedRegions::solve(board2);
    cout << "\nAfter DFS:\n";
    TestUtils::printBoard(board2);
    
    // Test Case 3: All 'O's are captured
    cout << "\nTest Case 3: All 'O's are Captured\n";
    vector<vector<char>> board3 = {
        {'X', 'X', 'X', 'X'},
        {'X', 'O', 'O', 'X'},
        {'X', 'O', 'O', 'X'},
        {'X', 'X', 'X', 'X'}
    };
    
    cout << "Original Board:\n";
    TestUtils::printBoard(board3);
    
    SurroundedRegions::solve(board3);
    cout << "\nAfter DFS:\n";
    TestUtils::printBoard(board3);
    
    // Test Case 4: Edge cases - small boards
    cout << "\nTest Case 4: Small Boards\n";
    
    // Single cell
    vector<vector<char>> board4a = {{'O'}};
    cout << "Single 'O':\n";
    TestUtils::printBoard(board4a);
    
    SurroundedRegions::solve(board4a);
    cout << "After DFS:\n";
    TestUtils::printBoard(board4a);
    
    // Single row/column
    vector<vector<char>> board4b = {{'X', 'O', 'X'}};
    cout << "\nSingle Row:\n";
    TestUtils::printBoard(board4b);
    
    SurroundedRegions::solve(board4b);
    cout << "After DFS:\n";
    TestUtils::printBoard(board4b);
    
    // Test Case 5: Variation - Count and Size
    cout << "\nTest Case 5: Count and Size of Captured Regions\n";
    vector<vector<char>> board5 = {
        {'X', 'X', 'X', 'X'},
        {'X', 'O', 'O', 'X'},
        {'X', 'X', 'O', 'X'},
        {'X', 'X', 'X', 'X'}
    };
    
    cout << "Original Board:\n";
    TestUtils::printBoard(board5);
    
    auto [count, sizes] = SurroundedRegions::countAndSizeCapturedRegions(board5);
    cout << "Number of captured regions: " << count << "\n";
    cout << "Sizes of captured regions: ";
    for (int size : sizes) {
        cout << size << " ";
    }
    cout << "\n";
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. DFS vs BFS Approach:
   - DFS: More intuitive recursive solution, but can lead to stack overflow for large boards
   - BFS: Iterative approach with queue, safer for large boards
   - Union-Find: More complex but elegant solution, especially good for dynamic connectivity

2. Time and Space Complexity:
   - Time: O(m*n) for all approaches, as we need to visit each cell at most twice
   - Space: O(m*n) for DFS (call stack), BFS (queue), and Union-Find (parent array)

3. In-place Modification:
   - Using 'E' as temporary marker avoids using extra space for visited array
   - This is a common technique to save space in matrix problems

4. Edge Cases to Consider:
   - Empty board
   - Single cell/row/column
   - All 'X's or all 'O's
   - No captured regions (all 'O's connected to border)

5. Approach Strategy:
   - Instead of directly finding surrounded regions, it's easier to find border-connected regions and invert the result
   - This is a common pattern in graph problems: sometimes finding the complement is easier

COMMON MISTAKES TO AVOID:
1. Only checking the four borders instead of all cells on the borders
2. Forgetting to restore temporary markers
3. Incorrect DFS/BFS boundary checks
4. Not handling empty board or other edge cases
5. Using visited array when in-place modification is possible

RELATED PROBLEMS:
1. Number of Islands
2. Pacific Atlantic Water Flow
3. Max Area of Island
4. Walls and Gates
5. Number of Enclaves

REAL-WORLD APPLICATIONS:
1. Image Processing: Flood fill and region detection
2. Game Development: Territory capture in strategy games
3. Geography: Identifying landlocked regions
4. Network Analysis: Finding isolated network segments
5. VLSI Design: Identifying enclosed circuit components
*/
