/*
PROBLEM: Flood Fill
DIFFICULTY: Hard
COMPANIES: Amazon, Microsoft, Google, Facebook, Adobe, Uber
LEETCODE: https://leetcode.com/problems/flood-fill/

PROBLEM STATEMENT:
An image is represented by an m x n integer grid 'image' where image[i][j] represents the pixel value of the image.

You are also given three integers sr, sc, and color. You should perform a flood fill on the image starting from the pixel image[sr][sc].

To perform a flood fill, consider the starting pixel, plus any pixels connected 4-directionally to the starting pixel of the same color as the starting pixel, plus any pixels connected 4-directionally to those pixels (also with the same color), and so on. Replace the color of all of the aforementioned pixels with color.

Return the modified image after performing the flood fill.

Example 1:
Input: image = [[1,1,1],[1,1,0],[1,0,1]], sr = 1, sc = 1, color = 2
Output: [[2,2,2],[2,2,0],[2,0,1]]
Explanation: From the center of the image with position (sr, sc) = (1, 1) (i.e., the red pixel), all pixels connected by a path of the same color as the starting pixel (i.e., the blue pixels) are colored with the new color.
Note the bottom corner is not colored 2, because it is not 4-directionally connected to the starting pixel.

Example 2:
Input: image = [[0,0,0],[0,0,0]], sr = 0, sc = 0, color = 0
Output: [[0,0,0],[0,0,0]]
Explanation: The starting pixel is already colored 0, so no changes are made to the image.

APPROACH & INTUITION:
This is a classic flood fill problem that can be solved using either DFS or BFS:
1. Start from the given pixel (sr, sc)
2. Check its current color
3. If the new color is the same as the current color, no changes needed
4. Otherwise, use DFS/BFS to replace all connected pixels of the same color

TIME COMPLEXITY: O(m × n) where m and n are the dimensions of the image
SPACE COMPLEXITY: O(m × n) for the recursion stack or queue in the worst case

SDE II INTERVIEW FOCUS:
- Discuss both DFS and BFS approaches
- Handle edge cases (empty image, already same color)
- Avoid revisiting pixels by either modifying the image or using a visited array
- Discuss the trade-offs between recursive and iterative implementations

VARIATIONS:
1. What if we need to fill in 8 directions (including diagonals)?
2. What if we need to find the perimeter of the filled region?
3. What if we need to count the number of distinct regions?
*/

#include <bits/stdc++.h>
using namespace std;

class FloodFill {
public:
    // APPROACH 1: DFS (Recursive)
    static vector<vector<int>> floodFillDFS(vector<vector<int>>& image, int sr, int sc, int newColor) {
        if (image.empty() || image[0].empty()) return image;
        
        int m = image.size(), n = image[0].size();
        int originalColor = image[sr][sc];
        
        // If the starting pixel is already the new color, no need to do anything
        if (originalColor == newColor) return image;
        
        // Perform DFS
        dfs(image, sr, sc, originalColor, newColor, m, n);
        
        return image;
    }
    
private:
    static void dfs(vector<vector<int>>& image, int r, int c, int originalColor, int newColor, int m, int n) {
        // Base case: out of bounds or not the original color
        if (r < 0 || r >= m || c < 0 || c >= n || image[r][c] != originalColor) {
            return;
        }
        
        // Color current pixel
        image[r][c] = newColor;
        
        // Explore 4 directions
        dfs(image, r - 1, c, originalColor, newColor, m, n); // Up
        dfs(image, r + 1, c, originalColor, newColor, m, n); // Down
        dfs(image, r, c - 1, originalColor, newColor, m, n); // Left
        dfs(image, r, c + 1, originalColor, newColor, m, n); // Right
    }
    
public:
    // APPROACH 2: BFS (Iterative)
    static vector<vector<int>> floodFillBFS(vector<vector<int>>& image, int sr, int sc, int newColor) {
        if (image.empty() || image[0].empty()) return image;
        
        int m = image.size(), n = image[0].size();
        int originalColor = image[sr][sc];
        
        // If the starting pixel is already the new color, no need to do anything
        if (originalColor == newColor) return image;
        
        queue<pair<int, int>> q;
        q.push({sr, sc});
        
        // Directions: up, down, left, right
        int dx[] = {-1, 1, 0, 0};
        int dy[] = {0, 0, -1, 1};
        
        while (!q.empty()) {
            auto [r, c] = q.front();
            q.pop();
            
            // Color current pixel
            image[r][c] = newColor;
            
            // Explore 4 directions
            for (int i = 0; i < 4; i++) {
                int nr = r + dx[i];
                int nc = c + dy[i];
                
                if (nr >= 0 && nr < m && nc >= 0 && nc < n && image[nr][nc] == originalColor) {
                    q.push({nr, nc});
                }
            }
        }
        
        return image;
    }
    
    // APPROACH 3: DFS with Visited Array (Preserves Original Image)
    static vector<vector<int>> floodFillPreserve(vector<vector<int>>& image, int sr, int sc, int newColor) {
        if (image.empty() || image[0].empty()) return image;
        
        int m = image.size(), n = image[0].size();
        int originalColor = image[sr][sc];
        
        // If the starting pixel is already the new color, no need to do anything
        if (originalColor == newColor) return image;
        
        // Create a copy of the image to avoid modifying the original
        vector<vector<int>> result = image;
        vector<vector<bool>> visited(m, vector<bool>(n, false));
        
        dfsPreserve(result, visited, sr, sc, originalColor, newColor, m, n);
        
        return result;
    }
    
private:
    static void dfsPreserve(vector<vector<int>>& image, vector<vector<bool>>& visited, 
                          int r, int c, int originalColor, int newColor, int m, int n) {
        if (r < 0 || r >= m || c < 0 || c >= n || visited[r][c] || image[r][c] != originalColor) {
            return;
        }
        
        visited[r][c] = true;
        image[r][c] = newColor;
        
        dfsPreserve(image, visited, r - 1, c, originalColor, newColor, m, n);
        dfsPreserve(image, visited, r + 1, c, originalColor, newColor, m, n);
        dfsPreserve(image, visited, r, c - 1, originalColor, newColor, m, n);
        dfsPreserve(image, visited, r, c + 1, originalColor, newColor, m, n);
    }
    
public:
    // APPROACH 4: 8-Directional Flood Fill (Including Diagonals)
    static vector<vector<int>> floodFill8Dir(vector<vector<int>>& image, int sr, int sc, int newColor) {
        if (image.empty() || image[0].empty()) return image;
        
        int m = image.size(), n = image[0].size();
        int originalColor = image[sr][sc];
        
        if (originalColor == newColor) return image;
        
        queue<pair<int, int>> q;
        q.push({sr, sc});
        
        // 8 directions (including diagonals)
        int dx[] = {-1, -1, -1, 0, 0, 1, 1, 1};
        int dy[] = {-1, 0, 1, -1, 1, -1, 0, 1};
        
        while (!q.empty()) {
            auto [r, c] = q.front();
            q.pop();
            
            image[r][c] = newColor;
            
            for (int i = 0; i < 8; i++) {
                int nr = r + dx[i];
                int nc = c + dy[i];
                
                if (nr >= 0 && nr < m && nc >= 0 && nc < n && image[nr][nc] == originalColor) {
                    q.push({nr, nc});
                }
            }
        }
        
        return image;
    }
    
    // APPROACH 5: Find Perimeter of Filled Region
    static int findPerimeter(vector<vector<int>>& image, int sr, int sc) {
        if (image.empty() || image[0].empty()) return 0;
        
        int m = image.size(), n = image[0].size();
        int originalColor = image[sr][sc];
        
        // Make a copy to avoid modifying the original
        vector<vector<int>> tempImage = image;
        vector<vector<bool>> visited(m, vector<bool>(n, false));
        
        // First, mark the region with a temporary color
        dfsPreserve(tempImage, visited, sr, sc, originalColor, -1, m, n);
        
        // Now count perimeter
        int perimeter = 0;
        
        // Directions
        int dx[] = {-1, 1, 0, 0};
        int dy[] = {0, 0, -1, 1};
        
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (tempImage[i][j] == -1) {
                    for (int k = 0; k < 4; k++) {
                        int ni = i + dx[k];
                        int nj = j + dy[k];
                        
                        // Count edge as perimeter if it's out of bounds or different color
                        if (ni < 0 || ni >= m || nj < 0 || nj >= n || tempImage[ni][nj] != -1) {
                            perimeter++;
                        }
                    }
                }
            }
        }
        
        return perimeter;
    }
    
    // APPROACH 6: Count Distinct Regions
    static int countRegions(vector<vector<int>>& image) {
        if (image.empty() || image[0].empty()) return 0;
        
        int m = image.size(), n = image[0].size();
        vector<vector<bool>> visited(m, vector<bool>(n, false));
        
        int regions = 0;
        
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (!visited[i][j] && image[i][j] != 0) { // 0 represents empty space
                    regions++;
                    dfsMarkRegion(image, visited, i, j, m, n);
                }
            }
        }
        
        return regions;
    }
    
private:
    static void dfsMarkRegion(vector<vector<int>>& image, vector<vector<bool>>& visited, 
                            int r, int c, int m, int n) {
        if (r < 0 || r >= m || c < 0 || c >= n || visited[r][c] || image[r][c] == 0) {
            return;
        }
        
        visited[r][c] = true;
        
        dfsMarkRegion(image, visited, r - 1, c, m, n);
        dfsMarkRegion(image, visited, r + 1, c, m, n);
        dfsMarkRegion(image, visited, r, c - 1, m, n);
        dfsMarkRegion(image, visited, r, c + 1, m, n);
    }
};

// Utility functions for testing
class TestUtils {
public:
    static void printImage(vector<vector<int>>& image) {
        for (auto& row : image) {
            for (int pixel : row) {
                cout << pixel << " ";
            }
            cout << "\n";
        }
    }
    
    static vector<vector<int>> copyImage(vector<vector<int>>& image) {
        return vector<vector<int>>(image);
    }
};

// Comprehensive test cases
int main() {
    cout << "=== FLOOD FILL - COMPREHENSIVE TESTING ===\n\n";
    
    // Test Case 1: Standard example
    cout << "Test Case 1: Standard Example\n";
    vector<vector<int>> image1 = {
        {1, 1, 1},
        {1, 1, 0},
        {1, 0, 1}
    };
    
    cout << "Original Image:\n";
    TestUtils::printImage(image1);
    
    vector<vector<int>> image1_copy1 = TestUtils::copyImage(image1);
    vector<vector<int>> image1_copy2 = TestUtils::copyImage(image1);
    
    cout << "\nAfter DFS Flood Fill (sr=1, sc=1, color=2):\n";
    vector<vector<int>> dfsResult = FloodFill::floodFillDFS(image1_copy1, 1, 1, 2);
    TestUtils::printImage(dfsResult);
    
    cout << "\nAfter BFS Flood Fill (sr=1, sc=1, color=2):\n";
    vector<vector<int>> bfsResult = FloodFill::floodFillBFS(image1_copy2, 1, 1, 2);
    TestUtils::printImage(bfsResult);
    
    // Test Case 2: Starting pixel is already the target color
    cout << "\nTest Case 2: Starting Pixel Already Target Color\n";
    vector<vector<int>> image2 = {
        {0, 0, 0},
        {0, 0, 0}
    };
    
    cout << "Original Image:\n";
    TestUtils::printImage(image2);
    
    cout << "\nAfter Flood Fill (sr=0, sc=0, color=0):\n";
    vector<vector<int>> result2 = FloodFill::floodFillDFS(image2, 0, 0, 0);
    TestUtils::printImage(result2);
    
    // Test Case 3: Variations
    cout << "\nTest Case 3: Variations\n";
    vector<vector<int>> image3 = {
        {1, 1, 1},
        {1, 1, 0},
        {1, 0, 1}
    };
    
    cout << "Original Image:\n";
    TestUtils::printImage(image3);
    
    // 8-directional flood fill
    vector<vector<int>> image3_copy = TestUtils::copyImage(image3);
    cout << "\nAfter 8-Directional Flood Fill (sr=1, sc=1, color=2):\n";
    vector<vector<int>> result3 = FloodFill::floodFill8Dir(image3_copy, 1, 1, 2);
    TestUtils::printImage(result3);
    
    // Find perimeter
    cout << "\nPerimeter of Region at (1,1): " << FloodFill::findPerimeter(image3, 1, 1) << "\n";
    
    // Count regions
    vector<vector<int>> image4 = {
        {1, 1, 0},
        {0, 0, 0},
        {1, 0, 1}
    };
    cout << "\nImage with Multiple Regions:\n";
    TestUtils::printImage(image4);
    cout << "Number of Distinct Regions: " << FloodFill::countRegions(image4) << "\n";
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. DFS vs BFS for Flood Fill:
   - DFS: More intuitive with recursion, potentially deep call stack
   - BFS: Level-by-level expansion, better for large images

2. Edge Cases to Consider:
   - Empty image
   - Starting pixel already has the target color
   - Boundary checking

3. Performance Considerations:
   - Time complexity is O(m × n) for both DFS and BFS
   - Space complexity is O(m × n) for the call stack or queue
   - For very large images, iterative BFS may be preferred to avoid stack overflow

4. Variations and Extensions:
   - 8-directional fill vs 4-directional fill
   - Finding perimeter of a region
   - Counting distinct regions
   - Handling multiple colors or color ranges

COMMON MISTAKES TO AVOID:
1. Not checking if the starting pixel is already the target color
2. Forgetting boundary checks
3. Revisiting already filled pixels
4. Modifying the original image when a copy is required
5. Confusion between 4-directional and 8-directional connectivity

RELATED PROBLEMS:
1. Number of Islands
2. Surrounded Regions
3. Max Area of Island
4. Pacific Atlantic Water Flow
5. Island Perimeter

REAL-WORLD APPLICATIONS:
1. Image Editing Software (paint bucket tool)
2. Game Development (map coloring, territory marking)
3. Computer Vision (segmentation, region growing)
4. Geographic Information Systems (flood zone mapping)
5. PCB Design (trace connectivity checking)
*/
